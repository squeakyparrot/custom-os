

#include "kernel/task.h"

/* inspired by FreeRTOS prvCreateStaticTask
 * However, unlike FreeRTOS, our stack is already statically allocated on boot
 * and we do not have to create an array of StackType_t with ulStackDepth
 * elements*/
// tcb_handle_t task_create(taskfunction_t taskfunction) {
//   tcb_t *new_tcb;
//   (void)new_tcb;
//   (void)taskfunction;
// }