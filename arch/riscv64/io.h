

#ifndef H_ARCH_RISCV64_IO_H_
#define H_ARCH_RISCV64_IO_H_

#include <stdint.h>

/* Remember to use the uintptr_t type for addresses as they are guaranteed to
 * be big enough to hold a pointer. */
/* MMIO Reads */

static inline uint8_t read8(uintptr_t p_addr) {
  return *(volatile uint8_t *)p_addr;
}
static inline uint16_t read16(uintptr_t p_addr) {
  return *(volatile uint16_t *)p_addr;
}
static inline uint32_t read32(uintptr_t p_addr) {
  return *(volatile uint32_t *)p_addr;
}
static inline uint64_t read64(uintptr_t p_addr) {
  return *(volatile uint64_t *)p_addr;
}

/* MMIO Writes */
static inline void write8(uint8_t value, uintptr_t p_addr) {
  *(volatile uint8_t *)p_addr = value;
}
static inline void write16(uint16_t value, uintptr_t p_addr) {
  *(volatile uint16_t *)p_addr = value;
}
static inline void write32(uint32_t value, uintptr_t p_addr) {
  *(volatile uint32_t *)p_addr = value;
}
static inline void write64(uint64_t value, uintptr_t p_addr) {
  *(volatile uint64_t *)p_addr = value;
}

#endif /* H_ARCH_RISCV64_IO_H_ */