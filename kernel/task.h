
#ifndef H_KERNEL_TASK_H_
#define H_KERNEL_TASK_H_

#ifndef __ASSEMBLER__

#include <stddef.h>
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

  char   *stack_low;  /* low address of the stack boundary for this task. */
  char   *stack_high; /* high address of the stack boundary for this task. */
  int32_t id;         /* task id */
  int32_t priority;   /* task priority */
  taskstate_t state;  /* task state */

  int32_t
      criticalnesting; /* critical section nesting depth of the task itself */
  uintptr_t saved_sp;  /* the CONTENTS of the sp register AFTER pushing all
                          registers on stack during context switch */
} tcb_t;

/* create a handle as pointer type to a tcb
 * the application should hold then handle as long as the task is required.
 * the handle is required to interact with kernel task management functions. */
typedef tcb_t *tcb_handle_t;

/* functions */
tcb_handle_t
     task_create(taskentrypoint_t entrypoint, void *args, int32_t priority);
void task_delete(tcb_handle_t task_handle);

#endif /* __ASSEMBLER */

/* assembly offsets. These are required such that we could load values into
 * these symbols within the struct in assembly, as long as we have a reference
 * to where the tcb itself is. */
#define TCB_CRITICAL_NESTING_OFFSET (28)
#define TCB_SAVED_SP_OFFSET         (32)

#ifndef __ASSEMBLER__

_Static_assert((TCB_SAVED_SP_OFFSET == offsetof(tcb_t, saved_sp)),
               "Saved Stack Pointer's offset from TCB macro does not represent "
               "the real offset.");
_Static_assert((TCB_CRITICAL_NESTING_OFFSET ==
                offsetof(tcb_t, criticalnesting)),
               "Saved Critical Section Nesting Depth's offset from TCB macro "
               "does not represent "
               "the real offset.");

#endif /* __ASSEMBLER */

#endif /* H_KERNEL_TASK_H_ */