/**
 * @file platform.h
 *
 * @brief Platform specific properties
 */

#ifndef H_PLATFORM_QEMU_VIRT_PLATFORM_H_
#define H_PLATFORM_QEMU_VIRT_PLATFORM_H_

/* The QEMU virt board decides the tick frequency
 * of the timer independent of clock freq due to e.g DVFS.
 * It is set by default at 10MHz, which is defined in
 * qemu/include/hw/intc/riscv_aclint.h */
#define TIMEBASE_HZ 10000000UL

/* size of a general purpose register */
#define REGSIZE_BYTES (__riscv_xlen / 8)

#endif /* H_PLATFORM_QEMU_VIRT_PLATFORM_H_ */