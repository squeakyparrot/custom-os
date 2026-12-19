/**
 * @file memmap.h
 *
 * @brief Memory-mapped hardware peripheral addresses
 *        based on qemu/hw/riscv/virt.c
 */

#ifndef H_PLATFORM_QEMU_VIRT_MEMMAP_H_
#define H_PLATFORM_QEMU_VIRT_MEMMAP_H_

/* 0x00000000 /////////////////////////////////////////////////////// */

/* Core Local Interruptor (CLINT) */
#define CLINT_BASE    0x02000000UL
#define CLINT(hartid) (CLINT_BASE + 4 * hartid)

/* Machine software interrupts, starts at CLINT_BASE */
#define MSIP(hartid) (CLINT_BASE + 4UL * (hartid))

/* In RISC-V timer registers are not CSRs because they do not run on the same
 * voltage / freq circuits (see privilidged 2.1.2.1). They are treated as
 * MMIO peripherals.
 * There is a reg called "time" but it is not guaranteed to be up to date. */
/* Machine timer interrupts device, starts at CLINT_BASE + 0x4000UL */
#define MTIMECMP(hartid) (CLINT_BASE + 0x4000UL + 8UL * (hartid))
#define MTIME            (CLINT_BASE + 0x4000UL + 0x7ff8UL)

/* 0x10000000 /////////////////////////////////////////////////////// */

/* UART controller */
#define UART0_BASE 0x10000000UL

/* 0x80000000 /////////////////////////////////////////////////////// */

/* DRAM */
#define RAM_BASE 0x80000000UL

#endif /* H_PLATFORM_QEMU_VIRT_MEMMAP_H_ */