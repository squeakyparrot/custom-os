/**
 * @file swtch.h
 *
 * @brief This is the machine trap entry point. Unlike XV6, like FreeRTOS, we
 *        assume every entry to the trap MAY end up in a different context (switched)
 *        and therefore save all the registers up front and restore them later.
 *  
 *        In xv6 SWTCH.S, the vector is only used for same context trap handling
 *        and could get away with ony saving all regs that are not callee-saved 
 *
 */

#ifndef H_ARCH_RISCV64_SWTCH_H_
#define H_ARCH_RISCV64_SWTCH_H_

#include "platform/qemu-virt/platform.h"
#include "kernel/task.h"

#define STACK_CONTEXT_SIZE (256)

/* the slot offsets to save mepc and mstatus in the existing task's own stack frame*/
#define CONTEXT_MEPC_OFFSET    (0 * REGSIZE_BYTES) /* slot 0 (replaces hardwired zero) */
#define CONTEXT_MSTATUS_OFFSET (2 * REGSIZE_BYTES) /* slot 2 (replaces sp which is saved into the tcb itself) */

/* if a task function provided ever returns what should ra be? */
#define TASK_RETURN_ADDRESS    (0) /* not our business */

#ifndef __ASSEMBLER__

#include "stdint.h"

uintptr_t init_task_stack(char *stack_high,
                          taskentrypoint_t entrypoint,
                          void *args);
void restore_context(void);
#endif /* __ASSEMBLER__ */

#ifdef __ASSEMBLER__

/* Constants & Symbols ////////////////////////////////////////////// */

.extern currenttcb

/* Internal Macros /////////////////////////////////////////////////////// */

.macro SAVE_REGS
  /* REGISTER SLOTS
   * This block allocates STACK_CONTEXT_SIZE bytes on the stack and puhses 
   * all the registers required for a task to restore running (as if nothing
   * happened) onto the stack.
   * The slot number is first assigned using the register name (x0 - x31
   * corresponds to slot 0 and slot 31).
   * As some registers are not required to be saved (e.g. zero, gp) or are saved
   * by other means (e.g. sp) those slots are then free to be used to save other
   * registers.
   * In our case we need to save both mstatus (for interrupt enable bits) and
   * mepc (for resuming the task upon mret). 
   * The finalised slot assignment is therefore as follows:
   * 
   *   slot 0    mepc    <--- SP (low address)
   *   slot 1    ra
   *   slot 2    mstatus
   *   slot 3    unused
   *   slot 4    unused
   *   slot 5    x5
   *   slot 6    x6
   *       ....
   *   slot 31   x31             (high address)
   *   
   * */ 
  /* 32 reg slots * 8 bytes each */
  addi sp, sp, -STACK_CONTEXT_SIZE
  /* This is a context switch. No matter callee or caller saved or not, we should
   * save everything the program might need. */
  /* skip zero, its hardwired */
  sd ra,  1  * REGSIZE_BYTES(sp) /* return address, such that any se of ret still goes to the correct place when the task resumes */
  /* skip sp, we will save it into the tcb */
  /* skip gp, it is the same for the entire program due to the shared addr space */
  /* skip tp, assumed no thread local storage */
  sd x5 , 5  * REGSIZE_BYTES(sp) /* save the rest of all gp regs */
  sd x6 , 6  * REGSIZE_BYTES(sp)
  sd x7 , 7  * REGSIZE_BYTES(sp)
  sd x8 , 8  * REGSIZE_BYTES(sp)
  sd x9 , 9  * REGSIZE_BYTES(sp)
  sd x10, 10 * REGSIZE_BYTES(sp)
  sd x11, 11 * REGSIZE_BYTES(sp)
  sd x12, 12 * REGSIZE_BYTES(sp)
  sd x13, 13 * REGSIZE_BYTES(sp)
  sd x14, 14 * REGSIZE_BYTES(sp)
  sd x15, 15 * REGSIZE_BYTES(sp)
  sd x16, 16 * REGSIZE_BYTES(sp)
  sd x17, 17 * REGSIZE_BYTES(sp)
  sd x18, 18 * REGSIZE_BYTES(sp)
  sd x19, 19 * REGSIZE_BYTES(sp)
  sd x20, 20 * REGSIZE_BYTES(sp)
  sd x21, 21 * REGSIZE_BYTES(sp)
  sd x22, 22 * REGSIZE_BYTES(sp)
  sd x23, 23 * REGSIZE_BYTES(sp)
  sd x24, 24 * REGSIZE_BYTES(sp)
  sd x25, 25 * REGSIZE_BYTES(sp)
  sd x26, 26 * REGSIZE_BYTES(sp)
  sd x27, 27 * REGSIZE_BYTES(sp)
  sd x28, 28 * REGSIZE_BYTES(sp)
  sd x29, 29 * REGSIZE_BYTES(sp)
  sd x30, 30 * REGSIZE_BYTES(sp)
  sd x31, 31 * REGSIZE_BYTES(sp)

  /* use a recycled slot to save mstatus */
  csrr t0, mstatus
  sd t0, CONTEXT_MSTATUS_OFFSET(sp)

  /* Unlike FreeRTOS we choose not to save critical section nesting depth here 
   * because there is nothing to save. Each tcb already hold its own depth that
   * will be referneced on the critical section entry and exit functions. */
.endm

.macro RESTORE_REGS
  /* This is a context switch. No matter callee or caller saved or not, we should
   * save everything the program might need. */
  /* skip zero, its hardwired */
  ld ra,  1  * REGSIZE_BYTES(sp) /* return address, such that any se of ret still goes to the correct place when the task resumes */
  /* skip 2 sp, we will save it into the tcb */
  /* skip 3 gp, it is the same for the entire program due to the shared addr space */
  /* skip 4 tp, assumed no thread local storage */
  ld x5 , 5  * REGSIZE_BYTES(sp) /* save the rest of all gp regs */
  ld x6 , 6  * REGSIZE_BYTES(sp)
  ld x7 , 7  * REGSIZE_BYTES(sp)
  ld x8 , 8  * REGSIZE_BYTES(sp)
  ld x9 , 9  * REGSIZE_BYTES(sp)
  ld x10, 10 * REGSIZE_BYTES(sp)
  ld x11, 11 * REGSIZE_BYTES(sp)
  ld x12, 12 * REGSIZE_BYTES(sp)
  ld x13, 13 * REGSIZE_BYTES(sp)
  ld x14, 14 * REGSIZE_BYTES(sp)
  ld x15, 15 * REGSIZE_BYTES(sp)
  ld x16, 16 * REGSIZE_BYTES(sp)
  ld x17, 17 * REGSIZE_BYTES(sp)
  ld x18, 18 * REGSIZE_BYTES(sp)
  ld x19, 19 * REGSIZE_BYTES(sp)
  ld x20, 20 * REGSIZE_BYTES(sp)
  ld x21, 21 * REGSIZE_BYTES(sp)
  ld x22, 22 * REGSIZE_BYTES(sp)
  ld x23, 23 * REGSIZE_BYTES(sp)
  ld x24, 24 * REGSIZE_BYTES(sp)
  ld x25, 25 * REGSIZE_BYTES(sp)
  ld x26, 26 * REGSIZE_BYTES(sp)
  ld x27, 27 * REGSIZE_BYTES(sp)
  ld x28, 28 * REGSIZE_BYTES(sp)
  ld x29, 29 * REGSIZE_BYTES(sp)
  ld x30, 30 * REGSIZE_BYTES(sp)
  ld x31, 31 * REGSIZE_BYTES(sp)

  addi sp, sp, STACK_CONTEXT_SIZE
.endm

/* Loads a0 and a1 with registers expected by machinetrap(mecause, mepc) in trap.c*/
.macro LOAD_TRAP_ARGS
  csrr a0, mcause /* for the handler to inspect */
  csrr a1, mepc /* for the task to resume (and also the handler to inspect for debugging) */
.endm

.macro SAVE_SP
  ld t0, currenttcb /* load the global tcb pointer */
  sd sp, TCB_SAVED_SP_OFFSET (t0) /* save the current task's sp into the tcb struct */
.endm
.macro SWITCH_TO_TRAP_STACK
  la sp, trap_stack_high
.endm

/* during a context switch the scheduler might have modified where currenttcb points */
.macro LOAD_SP_AND_SWITCH_TO_TASK_STACK
  ld t0, currenttcb /* load the global tcb pointer */
  ld sp, TCB_SAVED_SP_OFFSET (t0) /* load the current task's sp from the tcb struct */
.endm

/* Macros to be used /////////////////////////////////////////////////////// */

/* unlike FreeRTOS, we are handling mcause triaging and mepc incrementing 
 * (depending the type of exception) in C code. We therefore do not require 2
 * separate save context to differentiate between whether it is an exception
 * or an interrupt.
 * after complete, a0 is mecuase and a1 is mepc */
.macro SAVE_CONTEXT_AND_SWITCH_TO_TRAP_STACK
  SAVE_REGS
  LOAD_TRAP_ARGS
  /* save mepc */
  sd a1, CONTEXT_MEPC_OFFSET(sp)
  SAVE_SP
  SWITCH_TO_TRAP_STACK
.endm

.macro RESTORE_CONTEXT
  LOAD_SP_AND_SWITCH_TO_TASK_STACK
  /* restore mepc */
  ld t0, CONTEXT_MEPC_OFFSET(sp)
  csrw mepc, t0
  /* restore mstatus */
  ld t0, CONTEXT_MSTATUS_OFFSET(sp)
  csrw mstatus, t0
  RESTORE_REGS
  mret
.endm

#endif /* __ASSEMBLER__ */

#endif /* H_ARCH_RISCV64_SWTCH_H_ */