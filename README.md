<h1 align="center">CUSTOM-OS</h1>
<p align="center">A minimal (to be Real-Time) bare metal kernel written in C</p>
<p align="center">TODO insert kernel flow diagram</p>

This is a bare-metal kernel targeting the QEMU RISC-V virt platform with the privilege extension enabled.  
The kernel plans to support 1 execution core and up to 8 independent execution contexts.

Bidirectionally traceable? Scoped? Precise requirements? Automated testing? 

## DEMO
At the current stage, a periodic interrupt of timer interrupts every **0.1s** is printed via UART onto the terminal:
```
Interrupt: Machine Timer
Interrupt: Machine Timer
Interrupt: Machine Timer
 ...
```

## Documentation

#### Developer Documentation
| File | Contents |
| :--- | :--- |
| [getting-started](docs/getting-started.md) | Environment setup, Building, Running the project. 

#### Design Documentation
| File | Contents |
| :--- | :--- |


## Roadmap



> [!WARNING]
> As of Dec 2026 the kernel is under heavy development. New items will be appended as development progresses. 

| Objective | Details |
| :--- | :--- |
| Implement Testing Framework | A testing framework is required for the project to expand to verify the kernel correctness and bidirectional traceability.
| Implement Context Switch | Only when the testing framework is stable, the new list functionalities and TCBs should be used to create a corporative scheduler.

## License
Distributed under MIT. See [license](LICENSE).

> [!NOTE]
> This repository contains **entirely handcrafted** code and Documentation.
> - NO unsupervised LLM generated code (vibe coding) was used.  
> - LLMs including ChatGPT 6.3 Astra were involved in auditing and architectual recommendations. 
