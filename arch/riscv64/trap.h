
#ifndef H_ARCH_RISCV64_TRAP_H_
#define H_ARCH_RISCV64_TRAP_H_

/* bitmasks */
#define MCAUSE_INTR (1UL << 63) /* interrupt vs exception bit */
#define MCAUSE_CODE (~MCAUSE_INTR)

/* Below contains the interrupt codes found in Chapter 2.1
 * of the privilidged manual */

/* Trap type (mcause bit 63) */
#define INTR_BIT_IS_INTR      1
#define INTR_BIT_IS_EXCEPTION 0

/* INTERRUPT CODES /////////////////////////////////////////////////////// */

/* Supervisor Software Interrupt */
#define INTR_SUPERVISOR_SW_INTR 1

/* Machine Software Interrupt */
#define INTR_MACHINE_SW_INTR 3

/* Supervisor Timer Interrupt */
#define INTR_SUPERVISOR_TIMER_INTR 5

/* Machine Timer Interrupt */
#define INTR_MACHINE_TIMER_INTR 7

/* Supervisor External Interrupt */
#define INTR_SUPERVISOR_EXT_INTR 9

/* Machine External Interrupt */
#define INTR_MACHINE_EXT_INTR 11

/* Counter Overflow Interrupt */
#define INTR_COUNTER_OVERFLOW_INTR 13

/* EXCEPTION CODES /////////////////////////////////////////////////////// */

/* Instruction Address Misaligned */
#define EXC_INSTR_ADDR_MISALIGNED 0

/* Instruction Access Fault */
#define EXC_INSTR_ACCESS_FAULT 1

/* Illegal Instruction */
#define EXC_ILLEGAL_INSTRUCTION 2

/* Breakpoint */
#define EXC_BREAKPOINT 3

/* Load Address Misaligned */
#define EXC_LOAD_ADDR_MISALIGNED 4

/* Load Access Fault */
#define EXC_LOAD_ACCESS_FAULT 5

/* Store/AMO Address Misaligned */
#define EXC_STORE_ADDR_MISALIGNED 6

/* Store/AMO Access Fault */
#define EXC_STORE_ACCESS_FAULT 7

/* Environment Call from U-mode */
#define EXC_ECALL_U_MODE 8

/* Environment Call from S-mode */
#define EXC_ECALL_S_MODE 9

/* Environment Call from M-mode */
#define EXC_ECALL_M_MODE 11

/* Instruction Page Fault */
#define EXC_INSTR_PAGE_FAULT 12

/* Load Page Fault */
#define EXC_LOAD_PAGE_FAULT 13

/* Store/AMO Page Fault */
#define EXC_STORE_PAGE_FAULT 15

/* Double Trap */
#define EXC_DOUBLE_TRAP 16

/* Software Check */
#define EXC_SOFTWARE_CHECK 18

/* Hardware Error */
#define EXC_HARDWARE_ERROR 19

#endif /* H_ARCH_RISCV64_TRAP_H_ */