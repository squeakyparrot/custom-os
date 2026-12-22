#include <stdint.h>

#ifndef H_KERNEL_CONSOLE_H_
#define H_KERNEL_CONSOLE_H_

void printint(int64_t number, int32_t base, int32_t issigned);
void printk(const char *fmt, ...);
void panic();

#endif /* H_KERNEL_CONSOLE_H_ */