
#include "kernel/task.h"
#include "arch/riscv64/swtch.h"
#include "kernel/config.h"
#include "kernel/console.h"
#include "kernel/list.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* statically allocate all task structs
 * this is explictly zeroed such that tasks[i].state will be UNUSED */
static tcb_t tasks[MAX_TASKS] = {0};

/* the pointer in global scope to the TCB of the task currently being run.
 * Updated live by the scheduler. */
tcb_t *currenttcb = NULL;

/* the counter in global scope for the number of tasks at any state at the
 * moment */
int32_t currentnumtasks;

/* scheduler circular linked lists. These represents states of tasks. */
static list_t ready_list[MAX_PRIORITY]; /* ready or running */
/* two types of blocked tasks, delayed and suspended. Delayed has a delay period
 * that will eventually expire, suspended is only entered when explcitly told to
 * and will be blocked forever (without an expiration)*/
static list_t delayed_list;
static list_t suspended_list;

/* the label from entry.S which marks the address of the bottom (end) of the
 * stack.
 * declaring as an array trick is from ld manual 3.5.5
 * https://sourceware.org/binutils/docs/ld/Source-Code-Reference.html
 * when we reference the symbol tasks_stack_high itself in code,
 * the array decays into a pointer and it gives you the address.
 *
 * NOTE: technically declaring this as
 *      extern char foo
 * (telling the compiler to interpret the bytes at foo as a char) and taking
 * the address using &foo works as well, but once you start doing pointer
 * arithmetic (eg. char *p = &foo; p += 100) it becomes undefined behaviour. */
extern char tasks_stack_low[];

void task_add_new_to_ready_list(tcb_t *newtcb);
void task_add_to_ready_list(tcb_t *tcb);

/* inspired by FreeRTOS prvCreateStaticTask
 * However, unlike FreeRTOS, our stack is already statically allocated on boot
 * and we do not have to create an array of StackType_t with ulStackDepth
 * elements*/
tcb_handle_t
task_create(taskentrypoint_t entrypoint, void *args, int32_t priority) {
  tcb_t  *new_tcb = NULL;
  int32_t new_taskid;

  /* sanity check */
  if (priority < 0 || priority > MAX_PRIORITY - 1) {
    panic("Task priority out of range");
  }

  /* find the first tcb that does not have a task assigned to it yet */
  for (new_taskid = 0; new_taskid < MAX_TASKS; new_taskid++) {
    /* if we found an unused slot, point the new tcb towards it */
    if (tasks[new_taskid].listitem.container == NULL) {
      new_tcb = &(tasks[new_taskid]);
      break;
    }
  }
  /* if we did not find an unused slot */
  if (new_tcb == NULL) {
    return NULL;
  }

  /* populate the stack region boundaries of this task */
  new_tcb->stack_low  = tasks_stack_low + (STACK_SIZE_TASK * (new_taskid));
  new_tcb->stack_high = tasks_stack_low + (STACK_SIZE_TASK * (new_taskid + 1));

  /* init id */
  new_tcb->id = new_taskid;
  /* init priority */
  new_tcb->priority = priority;
  /* init state */
  listitem_init(&(new_tcb->listitem));

  /* init task stack */
  new_tcb->saved_sp = init_task_stack(new_tcb->stack_high, entrypoint, args);

  /* setup the reference of the tcb's node's owner to be the tcb */
  listitem_set_owner(&(new_tcb->listitem), new_tcb);

  task_add_new_to_ready_list(new_tcb);

  currentnumtasks++;

  return new_tcb;
}

/* function to initialise currenttcb before first scheduler start. */
void task_add_new_to_ready_list(tcb_t *newtcb) {

  /* if this is the first task to be created, first initialise the linked lists
   */
  if (currentnumtasks == 0) {
    for (int32_t priority = MAX_PRIORITY - 1; priority >= 0; priority--) {
      list_init(&ready_list[priority]);
    }
    list_init(&delayed_list);
    list_init(&suspended_list);
  }

  /* if there are no current task */
  if (currenttcb == NULL) {
    /* just use this task as the new task */
    currenttcb = newtcb;
  } else {
    /* if the task we just created is more important than whatever we haave
     * previously created before the scheduler starts */
    if (newtcb->priority > currenttcb->priority) {
      currenttcb = newtcb;
    }
  }

  task_add_to_ready_list(newtcb);
}

void task_add_to_ready_list(tcb_t *tcb) {
  list_insertitem_roundrobin(&(ready_list[tcb->priority]), &(tcb->listitem));
}

/* selects the next task by priority and write it to currenttcb */
void select_next_task(void) {
  /* flag for if a non empty ready list is found */
  bool    found = false;
  int32_t priority;
  /* start from the highest priority */
  for (priority = MAX_PRIORITY - 1; priority >= 0; priority--) {
    /* if its actually got a task in it */
    if (ready_list[priority].count > 0) {
      found = true;
      break;
    }
  }
  if (!found) {
    /* that means none of the ready lists in all priorities has any task */
    panic("No task was found to be in the ready state. ");
  }
  /* now that we have the highest priority that has a task / tasks in it, pick
   * a task from that list */
  currenttcb = list_get_owner_of_next_entry(&(ready_list[priority]));
  /* sanity check */
  if (!currenttcb) {
    panic("Eligible task was round but current TCB is not set");
  }
}

/* TODO not implemented yet */
void task_delete(tcb_handle_t task_handle) {
  if (task_handle == NULL) {
    /* called from within the task deleting ourselves */
  } else {
    /* delete the task in the task handle provided */
  }
  currentnumtasks--;
}

void scheduler_start(void) {
  /* point the current tcb pointer to a valid task */
  select_next_task();

  /* switch context to the new current tcb. Upon mret this has the side effect
   * of enabling mstatus.MIE (as we previously set mstatus.MPIE to 1 in the
   * task's own context on its stack) */
  restore_context();
}