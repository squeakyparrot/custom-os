/**
 * @brief Handles kernel text output
 */

#include "console.h"
#include "arch/riscv64/riscv.h"
#include "drivers/uart.h"
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

/* index this arr to turn an int into a char */
static const char *digits = "0123456789ABCDEF";

/* prints an 64bit address in hex */
void printptr(uintptr_t value) {
  printk("0x");
  /* 64 bits, we first use the shift to discard the lower 60 bits, then reduce
   * it bit by bit eg shift 56 bits instead
   * so 0x 1234 5678 90AB CDEF after shifting 60 bits will be
   *    0x                   1
   */
  for (int shift = 60; shift >= 0; shift -= 4) {
    /* push the hex */
    uintptr_t digit = value >> shift;
    /* only preserve the last char */
    digit &= 0xfUL;
    /* use it to lookup the digits table */
    uart_putc(digits[digit]);
  }
}

/**
 * @brief
 *
 * @param number
 * @param base
 * @param issigned whether it is a signed number (no if 'u' specifier used)
 */
void printint(int64_t number, int32_t base, int32_t issigned) {
  /* backwards string buffer, int64_t max is 1 char for the sign + 19 numbers
   * if number = 1234, this will be {'4', '3', '2', '1'}*/
  char buffer[20];
  /* unsigned version of our int64_t number input. This is because say
   * number = INT64_MIN, we then make it positive before printing. But recall
   * INT64_MIN = -9223372036854775808
   * INT64_MAX =  9223372036854775807
   * the positive version of MIN does not fit in a int64_t. We therefore need
   * to receive the result as a uint64_t, which is what u_number is for. */
  uint64_t u_number;
  /* should we append a minus */
  int32_t negsign = 0;

  if (issigned && number < 0) {
    /* flip the number to +ve */
    u_number = number * -1;
    negsign  = 1;
  } else {
    u_number = number;
  }

  /* fill the buffer string backwards */
  /* for example number = 1234, number % 10 gives 4, number / 10 = 123*/
  int32_t idx = 0;
  /* this is do {} not while, because eg number = 1 base = 10 you need to print
   * first before checking 1 / 10 = 0 */
  do {
    buffer[idx] = digits[u_number % base];
    u_number /= base;
    idx++;
  } while (u_number != 0);
  /* add a minus sign at the end */
  if (negsign) {
    buffer[idx] = '-';
    idx++;
  }

  /* print it all out, backwards */
  while (idx > 0) {
    idx--;
    uart_putc(buffer[idx]);
  }
}

/* formats and prints a string */
void printk(const char *fmt, ...) {
  /* initialise variadics */
  va_list args;
  va_start(args, fmt);

  char   *p_string;  /* string traversal ptr for string args */
  int32_t state = 0; /* 0 mode vs % mode */
  char    char0 = 0; /* this char */
  char    char1 = 0; /* next char */
  char    char2 = 0; /* next next char */

  /* while not at the end of formatter string */
  for (int32_t idx = 0; fmt[idx]; idx++) {
    char0 = fmt[idx];
    /* 0 mode */
    if (state == 0) {
      if (char0 == '%') {
        state = '%'; /* next round enter % mode */
      } else {
        uart_putc(fmt[idx]); /* its an ordinary char */
      }

      /* % mode */
    } else if (state == '%') {
      /* reset next chars to 0 from last loop */
      char1 = 0;
      char2 = 0;
      /* access the next char in the fmt string by first checking
       * the prev char is not \0 */
      if (char0) {
        char1 = fmt[idx + 1];
      }
      if (char1) {
        char2 = fmt[idx + 2];
      }
      /* parse formatter
       * careful with integer promotion, char -> int = int32_t on rv64 */
      /* decimal signed */
      if (char0 == 'd') {
        printint(va_arg(args, int32_t), 10, 1);
      } else if (char0 == 'l' && char1 == 'd') {
        printint(va_arg(args, int64_t), 10, 1);
        idx++;
      } else if (char0 == 'l' && char1 == 'l' && char2 == 'd') {
        printint(va_arg(args, int64_t), 10, 1);
        idx += 2;
      }
      /* decimal unsigned */
      else if (char0 == 'u') {
        printint(va_arg(args, uint32_t), 10, 0);
      } else if (char0 == 'l' && char1 == 'u') {
        printint(va_arg(args, uint64_t), 10, 0);
        idx++;
      } else if (char0 == 'l' && char1 == 'l' && char2 == 'u') {
        printint(va_arg(args, uint64_t), 10, 0);
        idx += 2;
      }
      /* hexadecimal */
      else if (char0 == 'x') {
        printint(va_arg(args, uint32_t), 16, 0);
      } else if (char0 == 'l' && char1 == 'x') {
        printint(va_arg(args, uint64_t), 16, 0);
        idx++;
      } else if (char0 == 'l' && char1 == 'l' && char2 == 'x') {
        printint(va_arg(args, uint64_t), 16, 0);
        idx += 2;
      }
      /* others (%p, %c, %s, %%)*/
      /* pointer */
      else if (char0 == 'p') {
        printptr((uintptr_t)va_arg(args, void *));
      }
      /* char */
      else if (char0 == 'c') {
        uart_putc(va_arg(args, int32_t)); /* integer promotion, char -> int */
      }
      /* unsigned hex */
      else if (char0 == 's') {
        p_string = va_arg(args, char *);
        while (*p_string) {
          uart_putc(*(p_string));
          p_string++;
        }
      }
      /* % symbol NOTE this does not consume a va_arg!!! don't put a va_arg
       * inside! */
      else if (char0 == '%') {
        uart_putc('%');
      }
      /* Unknown formatter */
      else {
        /* just print the formatter itself */
        uart_putc('%');
        uart_putc(char0);
      }

      /* reset state because we're done parsing the arg */
      state = 0;
    }
  }

  /* end variadics */
  va_end(args);
}

__attribute__((noreturn)) void panic_impl(const char *reason, bool dumpargs) {

  /* disable all interrupts that will move the pc away from here. We should
   * halt forever */
  /* disable machine mode interrupt */
  w_mstatus(r_mstatus() & ~MSTATUS_MIE);

  /* disable all individual interrupt bits */
  w_mie(0UL);

  printk("==========================================\n");
  printk(" KERNEL PANIC!!!\n");
  printk("==========================================\n");
  printk(" Reason    : %s\n", reason);
  printk(" Hart      : %ld\n", r_mhartid());
  if (dumpargs) {
    printk(" mcause    : %lx\n", r_mcause());
    printk(" mepc      : %lx\n", r_mepc());
    printk(" mtval     : %ld\n", r_mtval());
    printk(" mstatus   : %lx\n", r_mstatus());
  }
  printk("==========================================\n");

  for (;;)
    asm volatile("wfi");
}

void panic(const char *reason) { panic_impl(reason, false); }
void exception_panic(const char *reason) { panic_impl(reason, true); }