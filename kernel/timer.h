
#ifndef H_KERNEL_TIMER_H_
#define H_KERNEL_TIMER_H_

#include "platform/qemu-virt/platform.h"

#define TIMER_INTERVAL (TIMEBASE_HZ / 10)

/* functions */
void timerinit();
void timerarm();

#endif /* H_KERNEL_TIMER_H_ */