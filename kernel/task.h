
#ifndef H_KERNEL_TASK_H_
#define H_KERNEL_TASK_H_

#ifndef __ASSEMBLER__

#include <stdint.h>

/* function pointer type to the contents of the task to be run.
 * this follows the freertos standard fuction format. */
typedef void (*taskentrypoint_t)(void *args);

/* structs */
typedef enum {
  TASK_UNUSED,   /* tasks must be initialised to state 0 representing unused */
  TASK_READY,    /* eligible to be scheduled */
  TASK_RUNNING,  /* scheduled and executing */
  TASK_BLOCKED,  /* waiting for a time or an event */
  TASK_SUSPENDED /* explicitly disallowed to be scheduled */
} taskstate_t;

typedef struct {
  uint64_t ra;
  uint64_t sp;

  /* we (the switch function) are responsible for all callee-saved registers
   * when someone calls switch() */
  uint64_t s0;
  uint64_t s1;
  uint64_t s2;
  uint64_t s3;
  uint64_t s4;
  uint64_t s5;
  uint64_t s6;
  uint64_t s7;
  uint64_t s8;
  uint64_t s9;
  uint64_t s10;
  uint64_t s11;
} context_t;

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

  char   *stack_low;   /* low address of the stack boundary for this task. */
  char   *stack_high;  /* high address of the stack boundary for this task. */
  int32_t id;          /* task id */
  int32_t priority;    /* task priority */
  taskstate_t state;   /* task state */
  context_t   context; /* register set */

} tcb_t;

/* create a handle as pointer type to a tcb
 * the application should hold then handle as long as the task is required.
 * the handle is required to interact with kernel task management functions. */
typedef tcb_t *tcb_handle_t;

/* functions */
tcb_handle_t task_create(taskentrypoint_t entrypoint, int32_t priority);
void         task_delete(tcb_handle_t task_handle);

#endif /* __ASSEMBLER */

#endif /* H_KERNEL_TASK_H_ */