#include "arch/riscv64/riscv.h"
#include "kernel/console.h"
#include "kernel/timer.h"

extern void main(void);

void start(void) {

  /* setup timer for first tick */
  timerinit();

  /* enable the timer interrupt bit for machine mode */
  w_mie(r_mie() | MIE_MTIE);

  /* enable the global interrupt bit for machine mode */
  w_mstatus(r_mstatus() | MSTATUS_MIE);

  /* jump to user program */
  main();
}