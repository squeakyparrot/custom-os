#include <stdint.h>

#ifndef H_KERNEL_CONSOLE_H_
#define H_KERNEL_CONSOLE_H_

void printk(const char *);
void print_hex(uint64_t);
void panic();

#endif /* H_KERNEL_CONSOLE_H_ */