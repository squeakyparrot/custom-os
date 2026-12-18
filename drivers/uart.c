#include "drivers/uart.h"
#include "arch/riscv64/io.h"
#include "platform/qemu-virt/memmap.h"

/* ///////////////////////////////////////////////////////////// */

/* Register Offsets */
#define THR 0 /* Transmit Register */
#define LSR 5 /* Line status register */

/* Line Status Register Bitmasks */
#define LSR_THRE (1 << 5)

/* ///////////////////////////////////////////////////////////// */

void uart_putc(char c) {

  /* wait for the queue to clear */
  while ((read8(UART0_BASE + LSR) & LSR_THRE) == 0) {
  }
  /* put a byte in transmit */
  write8(c, (UART0_BASE + THR));
}
