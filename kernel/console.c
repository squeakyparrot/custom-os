/**
 * @brief Handles kernel text output
 */

#include "console.h"
#include "drivers/uart.h"
#include <stdint.h>

/* prints a string */
void printk(const char *str) {
  /* as long as the string is not done */
  while (*str != '\0') {
    uart_putc(*str);
    str++;
  }
}

/* prints a hex number */
void print_hex(uint64_t value) {
  const char *digits = "0123456789ABCDEF";

  printk("0x");

  /* 64 bits, we first use the shift to discard the lower 60 bits, then reduce
   * it bit by bit eg shift 56 bits instead
   * so 0x 1234 5678 90AB CDEF after shifting 60 bits will be
   *    0x                   1
   */
  for (int shift = 60; shift >= 0; shift -= 4) {
    /* push the hex */
    uint64_t digit = value >> shift;
    /* only preserve the last char */
    digit &= 0xfUL;
    /* use it to lookup the digits table */
    uart_putc(digits[digit]);
  }
}

__attribute__((noreturn)) void panic() {
  printk("Kernel Panic!");
  for (;;)
    asm volatile("wfi");
}