#include "kernel/console.h"

void trap_handler(unsigned long cause, unsigned long epc) {
  printk("Unhandled Trap!\n");

  printk("mcause = ");
  print_hex(cause);
  printk("\n");

  printk("mepc = ");
  print_hex(epc);
  printk("\n");

  while (1) {
    __asm__ volatile("wfi");
  }
}