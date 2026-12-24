
#ifndef H_KERNEL_TASK_H_
#define H_KERNEL_TASK_H_

/* constants */
#define MAX_TASKS (8)

#ifndef __ASSEMBLER__

#include <stdint.h>

/* function pointer type to the contents of the task to be run. 
 * this follows the freertos standard fuction format. */
typedef void (*taskfunction_t)(void *args);

/* structs */

/* Task Control Block*/
typedef struct {

  /*
   *       high address
   *  ---------------------- <-- stack_end
   *  |                    |
   *  |                    |
   *  |     USED STACK     |
   *  |                    |
   *  |                    |
   *  ---------------------- <-- stack_top
   *  |                    |
   *  |       UNUSED       |
   *  |                    |
   *  ---------------------- <-- stack_start
   *       low address
   *
   * pointer to the top of stack (sp) that has volatile memory,
   * accessed every 64bits (comes from XLEN， 8 bytes) such that we could write
   * e.g. stack_top--; that will move it by 64bits.
   * this follows FreeRTOS's approach.
   * note this does NOT mean we are manipulating sp. stack_top is NOT backed
   * backed by sp, and unlike manipulating sp every 8 bytes which violates the
   * ABI alignment requirements, stack_top-- (move by 8 bytes) does not.  */
  volatile uint64_t *stack_top;

  /* LOW ADDRESS of the stack. */
  uint64_t *stack_start;

  /* HIGH ADDRESS of the stack. */
  uint64_t *stack_end;

  int32_t priority;
  int32_t state;
} tcb_t;

/* pointer type to a Task Control Block */
typedef tcb_t *tcb_handle_t;

#endif /* __ASSEMBLER */

#endif /* H_KERNEL_TASK_H_ */