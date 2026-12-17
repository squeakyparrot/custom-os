#include "kernel/console.h"

void start(void) {

  printk("Hi\n");

  /* raise a breakpoint exeption */
  __asm__ volatile("ebreak");

  while (1) {
    __asm__ volatile("wfi");
  }
}