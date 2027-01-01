/**
 * @file memlayout.h
 *
 * @brief Kernel memory layout e.g. stack and virtual addresses
 */

#ifndef H_KERNEL_MEMLAYOUT_H_
#define H_KERNEL_MEMLAYOUT_H_

#include "kernel/config.h"

/* stack size in bytes of all tasks combined */
#define STACK_SIZE_ALL_TASKS (STACK_SIZE_TASK * MAX_TASKS)

/* Size of the stack in total including all tasks and kernel */
#define STACK_SIZE_TOTAL                                                       \
  (STACK_SIZE_ALL_TASKS + STACK_SIZE_KERNEL + STACK_SIZE_TRAP)

#endif /* H_KERNEL_MEMLAYOUT_H_ */