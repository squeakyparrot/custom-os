#include "arch/riscv64/riscv.h"
#include "kernel/console.h"
#include "kernel/timer.h"

extern void main(void);

void start(void) {

  /* explicitly disable interrupts globally until the scheduler is started.
   * see docs/design/boot.md */
  w_mstatus(r_mstatus() & ~MSTATUS_MIE);

  /* setup timer for first tick */
  timerinit();

  /* enable the timer interrupt bit for machine mode */
  w_mie(r_mie() | MIE_MTIE);

  /* jump to user program */
  main();
}