#include "arch/riscv64/trap.h"
#include "kernel/console.h"
#include "kernel/timer.h"
#include <stdint.h>

/* Main M mode trap handler, called by kernelvec.S. a0 is cause, a1 is epc */
void machinetrap(uint64_t cause, uint64_t epc) {

  /* unused */
  (void)epc;

  int64_t code = cause & MCAUSE_CODE; /* everything except top bit is code */
  int64_t intr_bit = (cause >> 63);   /* top bit is intr vs exc */

  if (intr_bit == INTR_BIT_IS_INTR) {
    switch (code) {
    case INTR_SUPERVISOR_SW_INTR:
      printk("Interrupt: Supervisor Software\n");
      panic();
      break;

    case INTR_MACHINE_SW_INTR:
      printk("Interrupt: Machine Software\n");
      panic();
      break;

    case INTR_SUPERVISOR_TIMER_INTR:
      printk("Interrupt: Supervisor Timer\n");
      panic();
      break;

    case INTR_MACHINE_TIMER_INTR:
      timerarm();
      printk("Interrupt: Machine Timer\n");
      break;

    case INTR_SUPERVISOR_EXT_INTR:
      printk("Interrupt: Supervisor External\n");
      panic();
      break;

    case INTR_MACHINE_EXT_INTR:
      printk("Interrupt: Machine External\n");
      panic();
      break;

    case INTR_COUNTER_OVERFLOW_INTR:
      printk("Interrupt: Counter Overflow\n");
      panic();
      break;

    default:
      printk("Interrupt: Unknown\n");
      panic();
      break;
    }
  } else if (intr_bit == INTR_BIT_IS_EXCEPTION) {
    switch (code) {
    case EXC_INSTR_ADDR_MISALIGNED:
      printk("Exception: Instruction Address Misaligned\n");
      panic();
      break;

    case EXC_INSTR_ACCESS_FAULT:
      printk("Exception: Instruction Access Fault\n");
      panic();
      break;

    case EXC_ILLEGAL_INSTRUCTION:
      printk("Exception: Illegal Instruction\n");
      panic();
      break;

    case EXC_BREAKPOINT:
      printk("Exception: Breakpoint\n");
      panic();
      break;

    case EXC_LOAD_ADDR_MISALIGNED:
      printk("Exception: Load Address Misaligned\n");
      panic();
      break;

    case EXC_LOAD_ACCESS_FAULT:
      printk("Exception: Load Access Fault\n");
      panic();
      break;

    case EXC_STORE_ADDR_MISALIGNED:
      printk("Exception: Store/AMO Address Misaligned\n");
      panic();
      break;

    case EXC_STORE_ACCESS_FAULT:
      printk("Exception: Store/AMO Access Fault\n");
      panic();
      break;

    case EXC_ECALL_U_MODE:
      printk("Exception: Environment Call from U-mode\n");
      panic();
      break;

    case EXC_ECALL_S_MODE:
      printk("Exception: Environment Call from S-mode\n");
      panic();
      break;

    case EXC_ECALL_M_MODE:
      printk("Exception: Environment Call from M-mode\n");
      panic();
      break;

    case EXC_INSTR_PAGE_FAULT:
      printk("Exception: Instruction Page Fault\n");
      panic();
      break;

    case EXC_LOAD_PAGE_FAULT:
      printk("Exception: Load Page Fault\n");
      panic();
      break;

    case EXC_STORE_PAGE_FAULT:
      printk("Exception: Store/AMO Page Fault\n");
      panic();
      break;

    case EXC_DOUBLE_TRAP:
      printk("Exception: Double Trap\n");
      panic();
      break;

    case EXC_SOFTWARE_CHECK:
      printk("Exception: Software Check\n");
      panic();
      break;

    case EXC_HARDWARE_ERROR:
      printk("Exception: Hardware Error\n");
      panic();
      break;

    default:
      printk("Exception: Unknown\n");
      panic();
      break;
    }
  } /* intr_bit not 0 nor 1 is not possible due to bitshifts */

  return;
}
