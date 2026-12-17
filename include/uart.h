/* include/uart.h */
#ifndef H_INCLUDE_UART_H_
#define H_INCLUDE_UART_H_

/* Transmitter register */
#define UART_RBR_THR_OFFSET 0

/* Line status register */
#define UART_LSR_OFFSET 5

/* Transmitter Holding Register Empty */
#define UART_LSR_THRE_BITMASK (1 << 5)

/* functions */
extern void uart_putc(char);
void printk(const char *);
void print_hex(unsigned long);

#endif /* H_INCLUDE_UART_H_ */