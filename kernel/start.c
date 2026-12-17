#include "include/uart.h"

void kernel_main(void) {

  printk("Hi\n");

  __asm__ volatile("ebreak");

  while (1) {
    __asm__ volatile("wfi");
  }
}