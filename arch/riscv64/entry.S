
#include "arch/riscv64/riscv.h"
#include "kernel/memlayout.h"
#include "platform/qemu-virt/platform.h"

/* Switch section to .text.boot */
.section .text.boot
/* make _start globally visible */
.globl _start 
/* label at current address */
_start: 
  /* init stack pointer */
  la sp, stack_end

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
  /* go to start() in start.c */
  call start

/* in case start accidentally returns we don't execute whatevers next */
spin:
  j spin


/* Switch section to bss */
.section .bss
/* align start of stack before creating stack */
.balign STACK_ALIGNMENT_BYTE
/* Add a symbol as the start of the stack */
.globl stack_start
stack_start:
  /* Add STACK_DEPTH_TOTAL bytes of nothing
   * in reality think of this space as a giant array of uint64_t elements
   * although the numerical value of stack depth here is in bytes. */
  .space STACK_DEPTH_TOTAL
/* Add a symbol at the current location as the end of the stack. */
.globl stack_end
stack_end:
/* NOTE: see linkerscript __bss_start labels. These are exactly the same. 
 *The linker knows this is in bss, so it naturally knows where stack_bottom
 *and stack_top's address is in the final program */
