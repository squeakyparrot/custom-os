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

The important thing is that ``swtch.S`` calls ``ret`` at the end. We did not save ``mepc``, ``mstatus``! Those CSRs do not belong to the tasks, they belong to the hart, but they control how the task is going to be run. 

Therefore jumping to the next thread we need to ensure we save both, such that when ``machinetrap`` returns say after Task A -> Task B -> Task A again, we could restore the saved mepc and mstatus in that task's frame. 