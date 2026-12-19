
#include "kernel/timer.h"
#include "arch/riscv64/io.h"
#include "arch/riscv64/riscv.h"
#include "platform/qemu-virt/memmap.h"
#include <stdint.h>

void timerinit() {
  uintptr_t p_mtimecmp = MTIMECMP(r_mhartid());
  uint64_t  now        = read64(MTIME);
  /* Set timer to be 0.1s ahead*/
  write64(now + TIMER_INTERVAL, p_mtimecmp);
}

void timerarm() {
  /* get the addr and value of the mtimecmp memmap reg for our hart */
  uintptr_t p_mtimecmp = MTIMECMP(r_mhartid());
  uint64_t  timecmp    = read64(p_mtimecmp);
  /* increment mtimecmp to the next time we want a clock intr
   * don't go increment mtime and write to mtimecmp as reading has latency
   * and we will drift slower */
  timecmp += TIMER_INTERVAL;
  write64(timecmp, p_mtimecmp);
}