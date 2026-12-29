# Program Memory Layout

## Description
The memory layout of the program is defined in the [linkerscript](../../platform/qemu-virt/linker.ld).

```mermaid
block
  block
    columns 1
    A(".text")
    B(".rodata")
    C(".data")
    D(".bss")
  end
```
## Assembly Labels in C

the lable itself is not an address, it has an address associated with the bytes underneath it.


```asm
stack_start:
  .space 4096
stack_end:
```

```c
extern char stack_start;
```

```c
extern char stack_end[];
```

```c
extern char stack_start[];
```

## Limitations

