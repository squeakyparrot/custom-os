#include <stdint.h>

#ifndef H_KERNEL_CONSOLE_H_
#define H_KERNEL_CONSOLE_H_

void printk(const char *fmt, ...);
void panic(const char *reason);
void exception_panic(const char *reason);

#endif /* H_KERNEL_CONSOLE_H_ */