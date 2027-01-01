#include "kernel/console.h"
#include "kernel/task.h"
#include <stdint.h>

void workloadA(void *args) {
  (void)args;
  printk("Hello, Workload A!\n");
  for (;;) {
    /* do nothing */
  }
}

extern char kernel_stack_low[];
extern char kernel_stack_high[];

void main(void) {

  tcb_handle_t task = task_create(workloadA, NULL, 1);
  (void)task;
  scheduler_start();

  for (;;) {
    asm volatile("wfi");
  }
}