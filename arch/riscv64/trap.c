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
      exception_panic("Supervisor Software Interrupt");
      break;

    case INTR_MACHINE_SW_INTR:
      exception_panic("Machine Software Interrupt");
      break;

    case INTR_SUPERVISOR_TIMER_INTR:
      exception_panic("Supervisor Timer Interrupt");
      break;

    case INTR_MACHINE_TIMER_INTR:
      timerarm();
      break;

    case INTR_SUPERVISOR_EXT_INTR:
      exception_panic("Supervisor External Interrupt");
      break;

    case INTR_MACHINE_EXT_INTR:
      exception_panic("Machine External Interrupt");
      break;

    case INTR_COUNTER_OVERFLOW_INTR:
      exception_panic("Counter Overflow Interrupt");
      break;

    default:
      exception_panic("Unknown Interrupt");
      break;
    }
  } else if (intr_bit == INTR_BIT_IS_EXCEPTION) {
    switch (code) {
    case EXC_INSTR_ADDR_MISALIGNED:
      exception_panic("Instruction Address Misaligned Exception");
      break;

    case EXC_INSTR_ACCESS_FAULT:
      exception_panic("Instruction Access Fault Exception");
      break;

    case EXC_ILLEGAL_INSTRUCTION:
      exception_panic("Illegal Instruction Exception");
      break;

    case EXC_BREAKPOINT:
      exception_panic("Breakpoint Exception");
      break;

    case EXC_LOAD_ADDR_MISALIGNED:
      exception_panic("Load Address Misaligned Exception");
      break;

    case EXC_LOAD_ACCESS_FAULT:
      exception_panic("Load Access Fault Exception");
      break;

    case EXC_STORE_ADDR_MISALIGNED:
      exception_panic("Store/AMO Address Misaligned Exception");
      break;

    case EXC_STORE_ACCESS_FAULT:
      exception_panic("Store/AMO Access Fault Exception");
      break;

    case EXC_ECALL_U_MODE:
      exception_panic("Environment Call from U-mode Exception");
      break;

    case EXC_ECALL_S_MODE:
      exception_panic("Environment Call from S-mode Exception");
      break;

    case EXC_ECALL_M_MODE:
      exception_panic("Environment Call from M-mode Exception");
      break;

    case EXC_INSTR_PAGE_FAULT:
      exception_panic("Instruction Page Fault Exception");
      break;

    case EXC_LOAD_PAGE_FAULT:
      exception_panic("Load Page Fault Exception");
      break;

    case EXC_STORE_PAGE_FAULT:
      exception_panic("Store/AMO Page Fault Exception");
      break;

    case EXC_DOUBLE_TRAP:
      exception_panic("Double Trap Exception");
      break;

    case EXC_SOFTWARE_CHECK:
      exception_panic("Software Check Exception");
      break;

    case EXC_HARDWARE_ERROR:
      exception_panic("Hardware Error Exception");
      break;

    default:
      exception_panic("Unknown Exception");
      break;
    }
  } /* intr_bit not 0 nor 1 is not possible due to bitshifts */

  return;
}
