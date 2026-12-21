## Environment Setup

For Debian/Ubuntu, below are the required packages to build and run the repository:
#### Build Toolchain Packages
```bash
$ sudo apt install \
    build-essential \
    gdb-multiarch \
    gcc-riscv64-unknown-elf \
    binutils-riscv64-unknown-elf \
```
#### QEMU Packages
```bash
$ sudo apt install \
    qemu-system-riscv \
    qemu-system-misc \
    qemu-user \
    qemu-utils \
```

## Building
``make`` is used as the build tool of the repository. To build the kernel, do:
```
$ make
```
This produces ``build/kernel.elf`` to be loaded by QEMU, and a disassembled assembly file ``build/kernel.dmp`` for debugging and cross-referencing.

## Running
The QEMU startup command is invokced by ``make``. To start the simulation, do:
```
$ make run
```

## Exiting the program
To stop the simulation in QEMU, press ``Ctrl-A`` then `X`.

## Language Server Protocol (LSP) Setup
This repository recommends the **clangd** langauge server. A ``compile_commands.json`` compilation database is required at repository root. This could be obtained using [Bear](https://github.com/rizsotto/bear) which intercepts build commands.
For Debian/Ubuntu, install bear:
```bash
$ sudo apt install bear
```
and run the build in bear:
```bash
$ bear -- make
```

## Code Formatter (Linter) Setup
This repository recommends the `clang-format` formatter. The exact formatting rules are defined in [.clang-format](../.clang-format).
