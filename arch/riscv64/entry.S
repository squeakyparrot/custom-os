
#include "arch/riscv64/riscv.h"
#include "kernel/memlayout.h"
#include "kernel/config.h"
#include "platform/qemu-virt/platform.h"

/* Switch section to .text.boot */
.section .text.boot
/* make _start globally visible */
.globl _start 
/* label at current address */
_start: 
  /* init stack pointer to the kernel stack high address */
  la sp, kernel_stack_high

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

/* mark stack region for all tasks combined*/
.globl tasks_stack_low
tasks_stack_low:
  /* Add STACK_SIZE_ALL_TASKS bytes of nothing
   * in reality think of this space as a giant array of uint64_t elements
   * although the numerical value of stack depth here is in bytes. */
  .space STACK_SIZE_ALL_TASKS
.globl tasks_stack_high
tasks_stack_high:

/* mark kernel stack region */
.globl kernel_stack_low
kernel_stack_low:
  .space STACK_SIZE_KERNEL
.globl kernel_stack_high
kernel_stack_high:

/* mark trap stack region */
.globl trap_stack_low
trap_stack_low:
  .space STACK_SIZE_TRAP
.globl trap_stack_high
trap_stack_high:


/* NOTE: see linkerscript __bss_start labels. These are exactly the same. 
 *The linker knows this is in bss, so it naturally knows where stack_bottom
 *and stack_top's address is in the final program */
