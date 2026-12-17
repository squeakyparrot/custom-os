#include "include/uart.h"
#include "include/platform.h"

void uart_putc(char c) {
  /* get a pointer to the uart base */
  volatile unsigned char *uart_base =
      (volatile unsigned char *)BOARD_UART0_BASE;

  /* the transmitter address is the base address */
  volatile unsigned char *uart_tx = uart_base;

  /* get a pointer to the lsr */
  volatile unsigned char *lsr =
      (volatile unsigned char *)(BOARD_UART0_BASE + UART_LSR_OFFSET);

  while ((*lsr & UART_LSR_THRE_BITMASK) == 0) {
  }
  /* put a byte inside it*/
  *uart_tx = c;
}

/* prints a string */
void printk(const char *str) {
  /* as long as the string is not done */
  while (*str != '\0') {
    uart_putc(*str);
    str++;
  }
}

/* prints a hex number */
void print_hex(unsigned long value) {
  const char *digits = "0123456789ABCDEF";

  printk("0x");

  /* 64 bits, we first use the shift to discard the lower 60 bits, then reduce
   * it bit by bit eg shift 56 bits instead
   * so 0x 1234 5678 90AB CDEF after shifting 60 bits will be
   *    0x                   1
   */
  int shift;
  for (shift = 28; shift >= 0; shift -= 4) {
    /* push the hex */
    unsigned long digit = value >> shift;
    /* only preserve the last char */
    digit &= 0xfUL;
    /* use it to lookup the digits table */
    uart_putc(digits[digit]);
  }

  printk("\n");
}