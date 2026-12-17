#!/usr/bin/bash

args=(
  # use the generic virt board
  -machine virt
  # Amount of RAM
  -m 128M
  # Number of Logical CPU (hart)
  -smp 1
  # use terminal, no graphics display
  -nographic
  # Don't load default opensbi firmware
  -bios none
  # Load our kernel
  -kernel build/kernel.elf
)
qemu-system-riscv64 "${args[@]}"
