#include "kernel/console.h"
#include <stdint.h>

void kerneltrap(uint64_t cause, uint64_t epc) {
  printk("Unhandled Trap!\n");

  printk("mcause = ");
  print_hex(cause);
  printk("\n");

  printk("mepc = ");
  print_hex(epc);
  printk("\n");

  while (1) {
    asm volatile("wfi");
  }
}

void clockintr() { /* TODO */ }