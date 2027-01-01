
#include "arch/riscv64/swtch.h"
#include "arch/riscv64/riscv.h"

.section .text

/* construct the initial stack frame containing the task context, for a task
 * that LOOKS LIKE IT HAS BEEN PREVIOUSLY INTERRUPTED. */
/* a0 is ptr to (address of) task stack_high,
 * a1 is ptr to (address of) task entrypoint
 * a2 is ptr to (address of) task arguments */
.globl init_task_stack
init_task_stack:
  /* for the slot convention see swtch.h */

  /* 32 reg slots * 8 bytes each */
  addi a0, a0, -STACK_CONTEXT_SIZE

  /* init task context mepc slot */
  sd a1, CONTEXT_MEPC_OFFSET(a0)
  /* init task context ra slot */
  li t0, TASK_RETURN_ADDRESS
  sd t0, 1 * REGSIZE_BYTES(a0)
  /* init task context mstatus slot using the exact same sequence in start(). */
  csrr t0, mstatus
  /* disable mstatus.MIE again if the init is called after the scheduler has
   * already started, otherwise we have already disable interrupts. */
  andi t0, t0, ~MSTATUS_MIE 
  /* flip mstatus.MPP bits to 11 such that on mret the privilege mode will be M.
   * As MSATUS_MPP doesn't fit in 12 bits we can't use ori, hence we li then or.
   */
  li t1, MSTATUS_MPP
  or t0, t0, t1
  /* flip the mstatus.MPIE bits to 1 such that on mret interrupts will be 
   * enabled. This is useful as mret is the last instruction we run upon
   * exiting from a trap / context switch. The hardware will set MIE = MPIE and
   * then MPIE = 1. */
  ori t0, t0, MSTATUS_MPIE
  /* store the to be mstatus in the correct stack slot */
  sd t0, CONTEXT_MSTATUS_OFFSET(a0)

  /* init task context a0 slot to the task args
   * caution: your dumbass should not write to a0, a0 here means the return
   * address of init_task_stack(). we should write to ths a0 slot within the 
   * stack frame of the new task which is slot 10. */
  sd a2, 10 * REGSIZE_BYTES(a0)

  /* yay */
  ret

.globl restore_context
restore_context:
  RESTORE_CONTEXT

# Docs 2.1.1.7: trap base must be aligned to a 4 byte boundary
.balign 4
.globl trap_entry
trap_entry:
  SAVE_CONTEXT_AND_SWITCH_TO_TRAP_STACK

  /* pass the mcause and mepc to the function as args */
  csrr a0, mcause
  csrr a1, mepc
  call machinetrap

  RESTORE_CONTEXT