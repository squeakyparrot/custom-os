
#include "arch/riscv64/io.h"
#include "platform/qemu-virt/memmap.h"
#include "platform/qemu-virt/platform.h"
#include <stdint.h>

void timerinit() {
  uint64_t now = read64(MTIME);
  /* Set timer to be 0.1s ahead*/
  write64(now + TIMEBASE_HZ * (1 / 10), MTIMECMP(0));
}