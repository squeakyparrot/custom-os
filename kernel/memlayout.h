/**
 * @file memlayout.h
 *
 * @brief Kernel memory layout e.g. stack and virtual addresses
 */

#ifndef H_KERNEL_MEMLAYOUT_H_
#define H_KERNEL_MEMLAYOUT_H_

#include "kernel/task.h"

/* PER STACK stack size in BYTES (unlike FreeRTOS). Each task has their own
 * stack plus the scheduler / kernel code also has its own stack.
 * WARNING this number MUST be a multiple of 16 bytes, as the stack pointer
 * of the entire program is allocated as a contiguous block and sp has to be
 * 16 byte aligned. */
#define STACK_SIZE_TASK      (4096)
#define STACK_SIZE_ALL_TASKS (STACK_SIZE_TASK * MAX_TASKS)

/* The kernel / scheduler's own stack */
#define STACK_SIZE_KERNEL (4096)

/* Size of the stack in total including all tasks and kernel */
#define STACK_SIZE_TOTAL (STACK_SIZE_ALL_TASKS + STACK_SIZE_KERNEL)

#ifndef __ASSEMBLER__
/* alignment checks */
_Static_assert(STACK_SIZE_TASK % 16 == 0,
               "Task stack size must be 16 byte aligned");
_Static_assert(STACK_SIZE_KERNEL % 16 == 0,
               "Kernel stack size must be 16 byte aligned");
#endif /* __ASSEMBLER__ */

#endif /* H_KERNEL_MEMLAYOUT_H_ */