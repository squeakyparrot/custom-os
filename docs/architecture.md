# Project Architecture

| Directory | Purpose |
| --- | --- |
`arch/`| Architecture-specific implementations (directly related to the processor design).
`platform/`| Information and implementations specific to the hardware platform (qemu `virt.c` in this project)
`drivers/`| Hardware drivers
`kernel/`| Kernel code including bringup, task management and other OS orchestration.
`tests/unit`| Unit tests, mostly concerning the kernel. |
`tests/integration`| Integration tests that mostly requires building the entire kernel and executing on QEMU. |
