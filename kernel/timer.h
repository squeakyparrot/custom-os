
#ifndef H_KERNEL_TIMER_H_
#define H_KERNEL_TIMER_H_

#include "platform/qemu-virt/platform.h"
#include <stdint.h>

/* The frequency of timer interrupts */
#define TIMER_HZ (10UL)
/* The interval between timer interrupts */
#define TIMER_INTERVAL (TIMEBASE_HZ / TIMER_HZ)

/* functions */
#ifndef __ASSEMBLER__

void     timerinit();
void     timerarm();
uint64_t getticks();
uint64_t getuptime();

#endif /* __ASSEMBLER__ */
#endif /* H_KERNEL_TIMER_H_ */