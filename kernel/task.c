
#include "kernel/task.h"
#include "kernel/memlayout.h"
#include <stddef.h>
#include <stdint.h>

/* statically allocate all task structs */
static tcb_t tasks[MAX_TASKS];

/* Bitmap of size MAX_TASKS bits for whether a task slot is occupied. */
static uint8_t task_slots_used = 0;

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
extern char tasks_stack_high[];

/* inspired by FreeRTOS prvCreateStaticTask
 * However, unlike FreeRTOS, our stack is already statically allocated on boot
 * and we do not have to create an array of StackType_t with ulStackDepth
 * elements*/
tcb_handle_t task_create(taskfunction_t taskfunction, int32_t priority) {
  tcb_t *new_tcb;

  /* flip the bitmap, 1 is now freee 0 is now occupied */
  uint8_t task_slots_free = ~task_slots_used;

  /* if we run out of task slots */
  if (task_slots_free == 0) {
    return NULL;
  }

  /* find the first empty task slot using ctz
   * the logic is, say
   *    task_slots_used = 00000111
   * flipping it will give
   *   ~task_slots_used = 11111000
   * therefore counting trailing zeros will give 3 (trailing means zeros on the
   * right) and we know the next available task is at slot 3 (starts from 0) */
  uint32_t taskid = __builtin_ctz(task_slots_free);

  /* grab a ptr to the tcb struct belonging to the empty slot */
  new_tcb = &tasks[taskid];

  /* mark that slot as used */
  task_slots_used |= ((uint8_t)1 << taskid);

  /* populate the stack region boundaries of this task */
  new_tcb->stack_low =
      tasks_stack_high - (STACK_SIZE_TASK * (MAX_TASKS - taskid));
  /* as the end label is indexed with stride uint64_t it will advance 8 bytes
   * per pointer increment. */
  new_tcb->stack_high =
      tasks_stack_high - (STACK_SIZE_TASK * (MAX_TASKS - 1 - taskid));

  /* init id */
  new_tcb->id = taskid;
  /* init state */
  new_tcb->state = TASK_READY;
  /* init priority */
  new_tcb->priority = priority;

  (void)taskfunction;

  return new_tcb;
}

/* TODO not done yet */
void task_delete(tcb_handle_t task_handle) {
  /* mark that slot as unused */
  task_slots_used &= ~((uint8_t)1 << task_handle->id);
}
