.section .text

# Docs 2.1.1.7: trap base must be aligned to a 4 byte boundary
.balign 4

# TODO delete this whole thing we are nod doing xv6 anymore
.globl trap_entry
trap_entry:
  /* see xv6 book ch4.5, we push all caller-saved registers onto the
   * current stack */

  /* give ourselves stack space. Here sp is implicitly saved
   * and MUST be restored at the end of the trap.
   * sp MUST be moved by a multilple of 16 bytes from ABI requirements */
  addi sp, sp, -128

  /* save all regs. 8 bytes each.
   *
   * The registers here are from the ABI (see Calling Convention 1.1.1)
   * This includes (Table 1.) ra, t0-t2, a0-a7, t3-t6.
   * Other registers (e.g. s0-s11) are already obligated by the ABI to restore
   * after machinetrap() and the compiler should restore them 
   * 
   * The reason is, as the program enter a preempted interrupt,
   * say the original program is  
   *    li   t0, 100
   *    li   t1, 200
   *                  <-- timer interrupt
   *    add  t2, t0, t1
   * that function we just interrupted might be using any of the registers it is
   * allowed to use (i.e. those NOT preserved across calls, that the executing
   * function would NOT have resotred by themselves)
   * then since we call the C machine trap handler from this S script:
   *    call machinetrap <-- this is a function call
   * we should assume all registers that are NOT preserved across function calls
   * WILL BE DESTROYED by our call.
   *
   * Therefore all registers that are NOT CALLEE-SAVED is our responsibility
   * to record and restore such that the interrupted function could continue
   * executing without knowing the interrupt ever happened. 
   *
   */
  sd ra, 0(sp)
  sd t0, 8(sp)
  sd t1, 16(sp)
  sd t2, 24(sp)
  sd a0, 32(sp)
  sd a1, 40(sp)
  sd a2, 48(sp)
  sd a3, 56(sp)
  sd a4, 64(sp)
  sd a5, 72(sp)
  sd a6, 80(sp)
  sd a7, 88(sp)
  sd t3, 96(sp)
  sd t4, 104(sp)
  sd t5, 112(sp)
  sd t6, 120(sp)

  /* pass the mcause and mepc to the function as args */
  csrr a0, mcause
  csrr a1, mepc
  call machinetrap

  /* restore all the regs */
  ld ra, 0(sp)
  ld t0, 8(sp)
  ld t1, 16(sp)
  ld t2, 24(sp)
  ld a0, 32(sp)
  ld a1, 40(sp)
  ld a2, 48(sp)
  ld a3, 56(sp)
  ld a4, 64(sp)
  ld a5, 72(sp)
  ld a6, 80(sp)
  ld a7, 88(sp)
  ld t3, 96(sp)
  ld t4, 104(sp)
  ld t5, 112(sp)
  ld t6, 120(sp)

  /* restore stack pointer */
  addi sp, sp, 128

  /* return to execution */
  mret