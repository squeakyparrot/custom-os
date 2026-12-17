

/* Switch section to .text.boot */
.section .text.boot
/* make _start globally visible */
.globl _start 
/* label at current address */
_start: 
  /* init stack pointer */
  la sp, stack_top

  /* == clear bss == */
  /* load bss boundaries */
  la t0, __bss_start
  la t1, __bss_end
clear_bss_loop:
  /* have we reached the end? */
  beq t0, t1, bss_done
  /* store byte at memory address t0+0
   * 0(t0) signifies it is memory addressing syntax 
   * if you write sb zero, t0 it will upset the assembler*/
  sb zero, 0(t0)
  /* advance */
  addi t0, t0, 1
  j clear_bss_loop


bss_done:
  /* before entering the kernel, define the trap handler */
  la t0, trap_entry
  /* put the address of trap entry into mtvec */
  csrw mtvec, t0


  call kernel_main
  # Although the function does not return, it is good practice
  # to trap a return of the function
  # csrrw x0, cycle, x0 # Attempt to write to the csr, that will cause illegal insturction.

.balign 4

trap_entry:
  /* pass the mcause and mepc to the function as args */
  csrr a0, mcause
  csrr a1, mepc
  call trap_handler

/* Switch section to bss */
.section .bss
# Align stack at 16 byte boundary
.balign 16
# Add a symbol at the CURRENT LOCATION (current offset) called stack_bottom
stack_bottom:
  # Advance the offset by 16384 bytes
  .space 16384
# Add a symbol at the current location as the top of the stack.
stack_top:
# NOTE: see linkerscript __bss_start labels. These are exactly the same. 
# The linker knows this is in bss, so it naturally knows where stack_bottom
# and stack_top's address is in the final program

