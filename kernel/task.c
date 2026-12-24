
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
 * declaring as an array trick is from ld manual 3.5.5 */
extern uint64_t tasks_stack_end[];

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
   * right) and we know the next available task is at slot 4 */
  uint32_t empty_slot_idx = __builtin_ctz(task_slots_free);

  /* grab a ptr to the tcb struct belonging to the empty slot */
  new_tcb = &tasks[empty_slot_idx];

  /* mark that slot as used */
  task_slots_used |= ((uint8_t)1 << empty_slot_idx);

  /* TODO revisit this to see what the fuck is going on */
  /* populate the task properties */
  new_tcb->stack_end = tasks_stack_end;
  /* as the end label is indexed with stride uint64_t it will advance 8 bytes
   * per pointer increment. */
  new_tcb->stack_start =
      tasks_stack_end - (uint64_t)(STACK_SIZE_PER_TASK / sizeof(uint64_t));
  /* initially there is nothing on the stack */
  new_tcb->stack_top = tasks_stack_end;
  /* assign a priority */
  new_tcb->priority = priority;

  (void)taskfunction;

  return new_tcb;
}