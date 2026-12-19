## Knowledge Ownership
``arch/`` contains architecture specific controls to the cpu
``platform/`` contains parameters of the hardware board (in this case qemu virt)
``drivers/`` contains hardware drivers
``kernel/`` contains the os behaviour

## Setup LSP
Use Bear
```
bear -- make
```
That will generate the compile commands json.

## To build
```
make
```

## To run
```
make run
```

## To exit the program
Press Ctrl-A then x to exit.

## RISC V virt Board
The board is specified in
https://github.com/qemu/qemu/blob/master/hw/riscv/virt.c
https://www.qemu.org/docs/master/system/riscv/virt.html

## Compiler Flags Docs specifically for RISC-V
https://llvm.org/docs/RISCVUsage.html
https://gcc.gnu.org/onlinedocs/gcc/RISC-V-Options.html

## UART Datasheet
Register map is on table 7.7.1
https://www.ti.com/product/TL16C550C

Learn more about UART:
https://kiarie404.github.io/CSC-416-4TH/main_site/Documentation_books/Developer%20Documentation/book/the_uart_theory.html