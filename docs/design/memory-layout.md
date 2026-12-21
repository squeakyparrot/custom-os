# Program Memory Layout

## Description
The memory layout of the program is defined in the [linkerscript](../../platform/qemu-virt/linker.ld).

```mermaid
block
  block
    columns 1
    A(".text")
    B(".rodata")
    B(".data")
  end
```

## Limitations

