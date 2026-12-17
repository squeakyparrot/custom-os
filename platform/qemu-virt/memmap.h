/**
 * @file memmap.h
 *
 * @brief Physical hardware addresses
 */

#ifndef H_PLATFORM_QEMU_VIRT_MEMMAP_H_
#define H_PLATFORM_QEMU_VIRT_MEMMAP_H_

#define RAM_BASE 0x80000000UL

/* Interrupt controller (core local) */
#define CLINT_BASE 0x02000000UL

/* Address of the UART controller */
#define UART0_BASE 0x10000000UL

/* timer runs at 10MHz
 * on the QEMU Virt board, the timer is independent of the
 * clock cycles. It just tickes 10M times per simulated second. */
#define TIMEBASE_FREQ 10000000UL

#endif /* H_PLATFORM_QEMU_VIRT_MEMMAP_H_ */