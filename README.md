> [!NOTE]
> This repository contains **entirely handcrafted** code and documendation.
- NO unsupervised LLM generated code (vibe coding) was used.  
- LLMs including ChatGPT 6.3 Astra were involved in auditing and architectual recommendations. 

<h1 align="center">CUSTOM-OS</h1>
<p align="center">A minimal (to be Real-Time) bare metal kernel written in C</p>
<p align="center">TODO insert kernel flow diagram</p>

This is a bare-metal kernel argeting the QEMU RISC-V virt platform with the privilidged extension enabled.  
The kernel supports 1 execution core and up to 8 independent execution contexts.

## DEMO
At the current stage, a periodic interrupt of timer interrupts every **0.1s** is printed via UART onto the terminal:
```
Interrupt: Machine Timer
Interrupt: Machine Timer
Interrupt: Machine Timer
 ...
```

## Documendation
All documendations are stored under [docs](docs/). The relevant documendations for each kernel component can be found below:

#### Developer Documendation
| File | Contents |
| :--- | :--- |
| [getting-started](docs/getting-started.md) | Environment setup, Building, Running the project. 

#### Design Documendation
| File | Contents |
| :--- | :--- |


## Roadmap

As of 21 Dec 2026 the kernel is under heavy development. New items will be appended as development progresses. 

| Objective | Details | Status |
| :--- | :--- | ---: |
| Trap Handler | - Create a trap entry to save and load registers from memory <br> - Create a trap handler to triage trap codes. | [x]
| Periodic Timer | - Create a hardware timer interrupt handler <br> - Trigger periodic interrupts | [x]
| Tasks | - Create a task control block structure <br> - Create a stack for each task <br> | [ ]
| Scheduler | - Implement context switching | [ ]
| Tasks Management | - Create an interface for tasks to be created, destroyed and switched between task states | [ ]

## License
Distributed under MIT. See [license](LICENSE.md).

