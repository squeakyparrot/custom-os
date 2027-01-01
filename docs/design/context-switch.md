### HEAVILY UNDER DEV

This kernel plans to follow xv6 styled preemptive interrupts. 
Roughly the plan is:

Say there are 2 tasks, A and B. They each have their own stack.

Now if task A is midway executing and we interrupt it by ``kernelvec.S`` then ``machinetrap``, the flow is

```mermaid
flowchart
    a["Task A"] --> intr[Timer Interrupt?]
    intr --> b["kernelvec.S"]
    b --> c["machinetrap()"]
    c --> d["yield()"]
    d --> e["sched()"]
    e --> f["swtch.S"]
    f --> g["scheduler"]
    g --> h["swtch.S"]
```

we then have
```mermaid
block
  block
    columns 5
    a["Task A frame"]:5
    b["kernelvec.S saved regs"]:5
    c["machinetrap() frame"]:5
    d["yield() frame"]:5
    e["sched() frame"]:5
  end
```

## Each task has their own msatus
To protect the critical section, each task must decide if they would like mstatus.MIE to be enabled or disabled themselves. 

## Critical Nesting Depth
For FreeRTOS, there exists `xCriticalNesting` which is a tracker for how many critical sections are entered.
Recall that a critical section can be entered nested:
```c
/* foo has no idea whether it is being called protected or not */
void list_helper(void) {
  enter_critical()
  // modify list;
  exit_critical()
}
void do_something_with_list(void) {
  enter_critical() /* in this case, before calling list_helper the section is already protected, so we end up with a nested critical section entry */
  if (some condition) {
    list_helper()
  }
  exit_critical()
}
void do_something_else_with_list(void) {
  /* suddenly the critical section inside list_helper is not redundant anymore because its unprotected when called */
  list_helper();
}
```
This matters because on critical section entry, MIE is set to 0 and then nesting depth is incremented. e.g.
```c
void enter_critical(void)
{
    disable_interrupts();
    critical_depth++;
}
void exit_critical(void)
{
    critical_depth--;
    if (critical_depth == 0)
    {
        enable_interrupts();
    }
}
```
2. On critical section exit, nesting depth is decremented. If the new nesting depth is 0 that means we have exited all nested critical sections, and MIE can be reenabled. 

There could be 1 copy of the active critical section nesting depth statically allocated, but we need to save it to the task and reload it when context switching. 

Which I don't like and am not following. Instead of this
```
enter_critical()      \
    {                             \
        disable_interrupts(); \
        currentcriticalsectiondepth++;       \
    }
```
and then treating a global copy of currentcriticalsectiondepth as a savable register etc, we could just
```
enter_critical()      \
    {                             \
        disable_interrupts(); \
        ++;       \
    }
```

TODO rewrite the nonsense below. 

The important thing is that ``swtch.S`` calls ``ret`` at the end. We did not save ``mepc``, ``mstatus``! Those CSRs do not belong to the tasks, they belong to the hart, but they control how the task is going to be run. 

Therefore jumping to the next thread we need to ensure we save both, such that when ``machinetrap`` returns say after Task A -> Task B -> Task A again, we could restore the saved mepc and mstatus in that task's frame. 