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

## Trap Stack

### How freertos works:
The kernel stack is both used for the startup itself and also interrupts. Say the following code
```c
int32_t banana = 42;
scheduler_start(); /* this never returns as it enters the first task's stack */
printf("%d\n", banana); // this will never execute
```
we are making an assumption (same as freertos) that any stack use before the start of the scheduler is dispensible and it never returns. This includes everything from the first moment we setup sp in entry.S all the way to the start of the scheduler, all stack use within it will be lost.

This is required because we then recycle the kernel stack for the trap. The trap stack starts from the BASE of the entire kernel stack (ignoring whatever is already on top of it from eg start() and main(), and because we know the start scheduler function never returns, loosing the stack does not matter.)

This assumption holds because your fridge / microwave / bicycle is not embedding an rtos inside another process, and therefore we do not really need a way to stop the scheduler. The scheduler just runs until it looses power.

We could technically save the sp in a statically allocated 64bit integer, before jumping the sp into the first task we first save the kernel stack sp into it, then on the next use of kernel stack eg in a trap, we first load sp from that integer such that any stack use is on top of the existing frame and not overwriting it. 

But that is a lot of machinery. 

For a few bytes of stack I would rather make a new stack for traps specifically instead.

## Limitations

