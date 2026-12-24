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
#define STACK_DEPTH_TASK (4096)

/* Size of the stack in total including all tasks + the scheduler */
#define STACK_DEPTH_TOTAL (STACK_DEPTH_TASK * (MAX_TASKS + 1))

#endif /* H_KERNEL_MEMLAYOUT_H_ */