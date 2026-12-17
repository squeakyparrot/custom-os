#!/usr/bin/bash

args=(
  # use the generic virt board
  -machine virt
  # Amount of RAM
  -m 128M
  # Number of Logical CPU (hart)
  -smp 4
  # use terminal, no graphics display
  -nographic
  # Don't load default opensbi firmware
  -bios none
  # Load our kernel
  -kernel kernel.elf
)
qemu-system-riscv32 "${args[@]}"
