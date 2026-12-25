# Machine Timer

This description covers the following source files:  
[timer.c](../../kernel/timer.c)

## Purpose
The Machine-mode Timer in RISC-V (Privileged 2.1.2.1) contains 2 memory-mapped 64bit registers, ``mtime`` and ``mtimecmp``. They are impelmented as memory maps instead of CSRs due to their nature of commonly being on a separate voltage / freqnecy circuit from the CPU in implementations. 

There exists a `mtime` CSR that shadows the address of the memmapped `mtime` registers, however it is not guaranteed to be immediately reflecting the most recent value.

``mtime`` is incremented on every timer tick. When ``mtime`` > ``mtimecmp``, a machine timer interrupt (code 7) is triggered. It is then the software's responsibility to schedule the next timer interrupt by moving ``mtimecmp`` forward.

The tick frequency is defined by the implemtation and is independent of the CPU clock (avoiding timer ticks depending on DVFS). 

The default timer tick frequency (in Hz) of the QEMU platform is set at 10MHz, defined in `qemu/include/hw/intc/riscv_aclint.h` 

## Timer configuration

During start, the kernel initialises the timer by first reading the current tick count ``mtime``, and advancing the previous deadline ``mtimecmp`` to ``mtime + TICK_INTERVAL_COUNT`` to schedule the first timer interrupt.

During main program execution, when a periodic timer interrupt is triggered, the timer handler rearms the timer by calculating the next deadline relative to the previous deadline (``mtimecmp + TICK_INTERVAL_COUNT``) and advancing ``mtimecmp`` using the new deadline.

## Rearming strategy

Calculating the next deadline relative to the previous deadline ``mtimecmp + TICK_INTERVAL_COUNT`` was deliberately chosen instead of relative to the current time (``mtime + TICK_INTERVAL_COUNT``), to prevent timer drift from accumulating. The latter would falsely include latency between the triggering of the timer interrupt and the subsequent reading of `mtime` during handling, thus not preserving the periodic nature of the timer interrupt.

## Limitations

The behaviour of the system if timer interrupt handling time exceeds ``TICK_INTERVAL_COUNT`` is unknown and to be tested. 