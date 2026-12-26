
#include "kernel/task.h"
#include "kernel/memlayout.h"
#include <stddef.h>
#include <stdint.h>

/* statically allocate all task structs
 * this is explictly zeroed such that tasks[i].state will be UNUSED */
static tcb_t tasks[MAX_TASKS] = {0};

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

/* inspired by FreeRTOS prvCreateStaticTask
 * However, unlike FreeRTOS, our stack is already statically allocated on boot
 * and we do not have to create an array of StackType_t with ulStackDepth
 * elements*/
tcb_handle_t task_create(taskentrypoint_t entrypoint, int32_t priority) {
  tcb_t  *new_tcb = NULL;
  int32_t new_taskid;

  /* find the first tcb that does not have a task assigned to it yet */
  for (new_taskid = 0; new_taskid < MAX_TASKS; new_taskid++) {
    /* if we found an unused slot, point the new tcb towards it */
    if (tasks[new_taskid].state == TASK_UNUSED) {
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
  /* init state to ready, similar to freertos */
  new_tcb->state = TASK_READY;

  /* zero the context TODO we don't have memset ?!?!?!?! */
  // memset(&new_tcb->context, 0, sizeof(new_tcb->context));
  /* setup the new context for executing*/
  new_tcb->context.ra = (uintptr_t)entrypoint;
  new_tcb->context.sp = (uintptr_t)(new_tcb->stack_high);

  return new_tcb;
}

/* TODO not done yet */
void task_delete(tcb_handle_t task_handle) {
  /* mark that slot as unused */
  task_handle->state = TASK_UNUSED;
}
