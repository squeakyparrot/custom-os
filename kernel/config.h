/**
 * @file config.h
 *
 * @brief Shadows user provided app.config.h, substitute default values
 *        and peform compiler time validations
 */
#ifndef H_KERNEL_CONFIG_H_
#define H_KERNEL_CONFIG_H_

#include "app/config.h"
#include "arch/riscv64/riscv.h"

#ifndef __ASSEMBLER__
#include <stdint.h>
#endif /* __ASSEMBLER__ */

/* SUBSTITUTE DEFAULT VALUES /////////////////////////////////////////////// */

/* the frequency of timer interrupts in hz */
#ifndef CONFIG_TICK_RATE_HZ
#define CONFIG_TICK_RATE_HZ (10)
#endif

/* maximum number of created tasks. */
#ifndef CONFIG_MAX_TASKS
#define CONFIG_MAX_TASKS (8)
#endif

/* maximum levels of priority, lowest is 0, any task MUST HAVE
 * priority < CONFIG_MAX_PRIORITY, it MUST NOT BE priority ==
 * CONFIG_MAX_PRIORITY. */
#ifndef CONFIG_MAX_PRIORITY
#define CONFIG_MAX_PRIORITY (2)
#endif

/* per stack stack size in bytes (unlike FreeRTOS). Each task has their own
 * stack plus the scheduler / kernel code also has its own stack.
 * WARNING this number MUST be a multiple of 16 bytes, as the stack pointer
 * of the entire program is allocated as a contiguous block and sp has to be
 * 16 byte aligned. */
#ifndef CONFIG_STACK_SIZE_TASK
#define CONFIG_STACK_SIZE_TASK (4096)
#endif

/* The kernel / startup code (from the moment we initialise sp to the moment
 * we switch onto the stack of the first task) in bytes */
#ifndef CONFIG_STACK_SIZE_KERNEL
#define CONFIG_STACK_SIZE_KERNEL (4096)
#endif

/* The trap handler / anything in between's stack in bytes */
#ifndef CONFIG_STACK_SIZE_TRAP
#define CONFIG_STACK_SIZE_TRAP (4096)
#endif

/* ENFORCE CONFIG DATA TYPES //////////////////////////////////////////////// */

#define TICK_RATE_HZ      ((uint64_t)CONFIG_TICK_RATE_HZ)
#define MAX_TASKS         (CONFIG_MAX_TASKS)
#define MAX_PRIORITY      (CONFIG_MAX_PRIORITY)
#define STACK_SIZE_TASK   (CONFIG_STACK_SIZE_TASK)
#define STACK_SIZE_KERNEL (CONFIG_STACK_SIZE_KERNEL)
#define STACK_SIZE_TRAP   (CONFIG_STACK_SIZE_TRAP)

/* COMPILE TIME VALIDATION ////////////////////////////////////////////////// */

/* handwritten asm is not compiled therefore we cannot perform compile time
 * validation */
/* TODO add an actual minimum size here after looking at the watermark */
#ifndef __ASSEMBLER__
/* alignment checks for task stack */
_Static_assert(
    STACK_SIZE_TASK % STACK_ALIGNMENT_BYTE == 0,
    "Task stack size not correctly aligned according to ABI requirements");
_Static_assert(STACK_SIZE_TASK != 0, "Task stack size cannot be zero.");
/* kernel stack */
_Static_assert(
    STACK_SIZE_KERNEL % STACK_ALIGNMENT_BYTE == 0,
    "Kernel stack size not correctly aligned according to ABI requirements");
/* trap stack */
_Static_assert(
    STACK_SIZE_TRAP % STACK_ALIGNMENT_BYTE == 0,
    "Trap stack size not correctly aligned according to ABI requirements");
_Static_assert(STACK_SIZE_KERNEL != 0, "Kernel stack size cannot be zero.");
/* timer */
_Static_assert(TICK_RATE_HZ > 0,
               "Tick rate of the kernel must be greater than 0 Hz.");
#endif /* __ASSEMBLER__ */

#endif /* H_KERNEL_CONFIG_H_ */