
## Interrupt Enabling Timing

On initial development with a trap handler but not a context switch handler, 
enabling interrupts (mstatus.MIE) globally before calling main() did not cause
much issues.
However once the scheduler was introduced, a global variable pointer exists to
point to the currently active TCB. That TCB is by design NULL before the scheduler
is started, presumably inside main().
The trap handler was then expanded to cover the entire context to facilitate context switching, which includes the final stack pointer and nesting depth. They require a valid tcb pointer to calculate an offset from the start of the struct (see task.c). 
That means if a trap from the timer fires before the scheduler is started, the TCB pointer is used as the offset base despite being invalid. 

The problematic sequence is as follows:

start() -> arm timer -> enable mie.MTIE -> enable mstatus.MIE -> Timer Interrupt! 
Then the trap SAVE_CONTEXT block attempts to ld currenttcb and use an offset to 
save sp onto the tcb. 

The correct sequence is therefore: 

start() -> DISABLE mstatus.MIE -> arm timer -> enable mie.MTIE -> main() ->
start scheduler -> ENABLE mstatus.MIE

Which guarantees we have a way of saving the context into the correct place 
(some in the tcb) once a trap fires. 
