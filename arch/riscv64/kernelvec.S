.section .text

# Docs 2.1.1.7: trap base must be aligned to a 4 byte boundary
.balign 4

.globl trap_entry
trap_entry:
  /* see xv6 book ch4.5, we push all caller-saved registers onto the
   * current stack */

  /* give ourselves stack space */
  addi sp, sp, -128

  /* save all regs we are responsible for. 8 bytes each */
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
  call trap_handler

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