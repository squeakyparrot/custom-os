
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
typedef enum {
  TASK_RUNNING,
  TASK_READY,
  TASK_BLOCKED,
  TASK_SUSPENDED
} taskState_t;

/* Task Control Block*/
typedef struct {

  /*        low address
   *  ----------------------  <-- stack_low
   *  |                    |
   *  |       UNUSED       |
   *  |                    |
   *  ----------------------  <-- sp
   *  |                    |
   *  |                    |      ^
   *  |     USED STACK     |      | stack grows towards low address
   *  |                    |      |
   *  |                    |
   *  ---------------------- <-- stack_high
   *       high address
   */

  /* LOW ADDRESS of the stack. */
  char *stack_low;

  /* HIGH ADDRESS of the stack. */
  char *stack_high;

  /* task id */
  int32_t id;

  /* task priority */
  int32_t priority;

  /* task state */
  taskState_t state;

} tcb_t;

/* pointer type to a Task Control Block */
typedef tcb_t *tcb_handle_t;

/* functions */
tcb_handle_t task_create(taskfunction_t taskfunction, int32_t priority);
void         task_delete(tcb_handle_t task_handle);

#endif /* __ASSEMBLER */

#endif /* H_KERNEL_TASK_H_ */