#include "arch/riscv64/riscv.h"
#include "kernel/console.h"
#include "kernel/timer.h"

void start(void) {

  /* setup timer for first tick */
  timerinit();

  /* enable the timer interrupt bit for machine mode */
  w_mie(r_mie() | MIE_MTIE);

  /* enable the global interrupt bit for machine mode */
  w_mstatus(r_mstatus() | MSTATUS_MIE);

  /* raise a breakpoint exeption */
  asm volatile("ebreak");

  for (;;) {
    asm volatile("wfi");
  }
}