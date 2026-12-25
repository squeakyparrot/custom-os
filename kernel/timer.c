
#include "kernel/timer.h"
#include "arch/riscv64/io.h"
#include "arch/riscv64/riscv.h"
#include "kernel/console.h"
#include "platform/qemu-virt/memmap.h"
#include "platform/qemu-virt/platform.h"
#include <stdint.h>

/* global tick counter from timer init
 * NOTE this is declared as volatile because the change itself is not
 * observable to the compiler. This could be incremented at anytime if
 * a timer interrupt is fired.  */
static volatile uint64_t timerticks = 0;

/* get the timer ticks count since timer init */
uint64_t getticks() { return timerticks; }

/* get the uptime (seconds, floored) since timer init derived from timer ticks
 * count
 * NOTE caution regarding overflow if multiplication of 2 UL numebers are done
 * here. timerticks can be as large as UINT64_MAX */
uint64_t getuptime() { return timerticks / TICK_RATE_HZ; }

/* increment tick count. If later multiple harts are in use, this should be
 * protected by an atomic lock OR declared as an _Atomic type.
 * for now since only 1 hart exists, protection is not required.
 * roughly this operation should compile into
 *  ld	  a5,0(a4)
 *  addi	a5,a5,1
 *  sd	  a5,0(a4)
 * to be fair this is not atomic, but it does not really matter if you attempt
 * to read between any of them because either represents a correct state.
 * anyways its still a good practice to check if we are the main hart
 * responsible for incrementing the global tick count. */
void incrementtick() {
  if (r_mhartid() == 0) {
    timerticks++;
  }
}

/* called by start.c */
void timerinit() {
  uintptr_t p_mtimecmp = MTIMECMP(r_mhartid());
  uint64_t  now        = read64(MTIME);
  /* set mtimecmp to prepare for the first intr */
  write64(now + TICK_INTERVAL_COUNT, p_mtimecmp);
}

/* called by trap.c. This function schedules the next timer interrupt. */
void timerarm() {
  /* get the addr and value of the mtimecmp memmap reg for our hart */
  uintptr_t p_mtimecmp = MTIMECMP(r_mhartid());
  uint64_t  timecmp    = read64(p_mtimecmp);
  /* increment mtimecmp to the next time we want a clock intr
   * don't go increment mtime and write to mtimecmp as reading has latency
   * and we will drift slower */
  timecmp += TICK_INTERVAL_COUNT;
  write64(timecmp, p_mtimecmp);
  incrementtick();
}
