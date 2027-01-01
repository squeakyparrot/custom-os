/**
 * @file riscv.h
 *
 * @brief RISC-V architecture specific wrappers
 */

#ifndef H_ARCH_RISCV64_RISCV_H_
#define H_ARCH_RISCV64_RISCV_H_

/* (ABI 2.1.1) stack pointer boundary alignment requirement in bytes */
#define STACK_ALIGNMENT_BYTE (16)

/* machine mode status */
/* mstatus.MIE, global interrupt enable */
#define MSTATUS_MIE (1UL << 3)
/* mstatus.MPIE, machine previous interrupt enable */
#define MSTATUS_MPIE (1UL << 7)
/* mstatus.MPP bit [12:11],machine previous privilege */
#define MSTATUS_MPP (3UL << 11)

#ifndef __ASSEMBLER__
#include <stdint.h>

/* CSR WRAPPERS /////////////////////////////////////////////////////// */
/* hard (core) id */
static inline uint64_t r_mhartid() {
  uint64_t buffer;
  asm volatile("csrr %0, mhartid" : "=r"(buffer));
  return buffer;
}
static inline uint64_t r_mstatus() {
  uint64_t buffer;
  asm volatile("csrr %0, mstatus" : "=r"(buffer));
  return buffer;
}
static inline void w_mstatus(uint64_t status) {
  asm volatile("csrw mstatus, %0" ::"r"(status));
}

/* machine exception program counter */
static inline uint64_t r_mepc() {
  uint64_t buffer;
  asm volatile("csrr %0, mepc" : "=r"(buffer));
  return buffer;
}
static inline void w_mepc(uint64_t status) {
  asm volatile("csrw mepc, %0" ::"r"(status));
}

/* machine trap value */
static inline uint64_t r_mtval() {
  uint64_t buffer;
  asm volatile("csrr %0, mtval" : "=r"(buffer));
  return buffer;
}
static inline void w_mtval(uint64_t status) {
  asm volatile("csrw mtval, %0" ::"r"(status));
}

/* machine cause */
static inline uint64_t r_mcause() {
  uint64_t buffer;
  asm volatile("csrr %0, mcause" : "=r"(buffer));
  return buffer;
}
static inline void w_mcause(uint64_t status) {
  asm volatile("csrw mcause, %0" ::"r"(status));
}

/* machine mode interrupt enable */
#define MIE_MTIE (1UL << 7)  /* timer interrupt bit */
#define MIE_MSIE (1UL << 3)  /* software interrupt bit */
#define MIE_MEIE (1UL << 11) /* external interrupt bit */
static inline uint64_t r_mie() {
  uint64_t buffer;
  asm volatile("csrr %0, mie" : "=r"(buffer));
  return buffer;
}
static inline void w_mie(uint64_t status) {
  asm volatile("csrw mie, %0" ::"r"(status));
}

#endif /* __ASSEMBLER__ */
#endif /* H_ARCH_RISCV64_RISCV_H_ */