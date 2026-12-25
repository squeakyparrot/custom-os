
#ifndef H_KERNEL_TIMER_H_
#define H_KERNEL_TIMER_H_

#include "kernel/config.h"
#include "platform/qemu-virt/platform.h"
#include <stdint.h>

/* The interval in number of ticks between timer interrupts */
#define TICK_INTERVAL_COUNT (TIMEBASE_HZ / TICK_RATE_HZ)

/* functions */
#ifndef __ASSEMBLER__

void     timerinit();
void     timerarm();
uint64_t getticks();
uint64_t getuptime();

#endif /* __ASSEMBLER__ */
#endif /* H_KERNEL_TIMER_H_ */