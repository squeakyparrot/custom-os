#include "kernel/console.h"
#include "kernel/task.h"
#include <stdint.h>

void workloadA(void *args) {
  (void)args;
  for (;;) {
    /* do nothing */
  }
}

extern char kernel_stack_low[];
extern char kernel_stack_high[];

void main(void) {

  tcb_handle_t task_0       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_1       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_2       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_3       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_4       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_5       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_6       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_7       = task_create(workloadA, NULL, 1);
  tcb_handle_t task_invalid = task_create(workloadA, NULL, 1);

  printk("For created tasks: \n");
  printk("Stack  Start              End                Size(bytes)\n");
  printk("Task 0 %p %p %lu\n",
         task_0->stack_low,
         task_0->stack_high,
         (uintptr_t)(task_0->stack_high - task_0->stack_low));
  printk("Task 1 %p %p %lu\n",
         task_1->stack_low,
         task_1->stack_high,
         (uintptr_t)(task_1->stack_high - task_1->stack_low));
  printk("Task 2 %p %p %lu\n",
         task_2->stack_low,
         task_2->stack_high,
         (uintptr_t)(task_2->stack_high - task_2->stack_low));
  printk("Task 3 %p %p %lu\n",
         task_3->stack_low,
         task_3->stack_high,
         (uintptr_t)(task_3->stack_high - task_3->stack_low));
  printk("Task 4 %p %p %lu\n",
         task_4->stack_low,
         task_4->stack_high,
         (uintptr_t)(task_4->stack_high - task_4->stack_low));
  printk("Task 5 %p %p %lu\n",
         task_5->stack_low,
         task_5->stack_high,
         (uintptr_t)(task_5->stack_high - task_5->stack_low));
  printk("Task 6 %p %p %lu\n",
         task_6->stack_low,
         task_6->stack_high,
         (uintptr_t)(task_6->stack_high - task_6->stack_low));
  printk("Task 7 %p %p %lu\n",
         task_7->stack_low,
         task_7->stack_high,
         (uintptr_t)(task_7->stack_high - task_7->stack_low));
  printk("Kernel %p %p %lu\n",
         kernel_stack_low,
         kernel_stack_high,
         (uintptr_t)(kernel_stack_high - kernel_stack_low));

  printk("The task handle for tasks exceeding max number of tasks is %p.\n",
         task_invalid);

  for (;;) {
    asm volatile("wfi");
  }
}