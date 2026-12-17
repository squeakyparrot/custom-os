#include "drivers/uart.h"
#include "platform/qemu-virt/memmap.h"

/* ///////////////////////////////////////////////////////////// */

/* Register Offsets */
#define THR 0 /* Transmit Register */
#define LSR 5 /* Line status register */

/* Line Status Register Bitmasks */
#define LSR_THRE (1 << 5)

/* ptr to the byte of uart base, allows fancy bytewise access with an array
 * e.g. instead of *(uart + THR) we can write uart[THR] */
static volatile unsigned char *const uart =
    (volatile unsigned char *)UART0_BASE;

/* ///////////////////////////////////////////////////////////// */

void uart_putc(char c) {

  /* wait for the queue to clear */
  while ((uart[LSR] & LSR_THRE) == 0) {
  }
  /* put a byte in transmit */
  uart[THR] = c;
}
