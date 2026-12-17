#!/usr/bin/bash
set -e

OUTPUT_NAME=kernel.elf

args=(
    -I.
    -O2
    -march=rv32imac
    -mabi=ilp32
    -mcmodel=medany
    -ffreestanding
    -fno-stack-protector
    -fno-pie
    -mno-relax
    -nostdlib
    -Wl,-T,linker.ld
    -Wl,--no-relax
    -Wall -Wextra
    entry.S
    kernel/start.c
    kernel/timer.c
    kernel/uart.c
    kernel/trap.c
    -o "$OUTPUT_NAME"
)

riscv64-unknown-elf-gcc "${args[@]}"

riscv64-unknown-elf-objdump -d "$OUTPUT_NAME" > program.dmp