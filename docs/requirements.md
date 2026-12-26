# Software Requiremenets Specification
> [!WARNING]
> Heavily WIP

TODO: For each task there should be a detailed description of the requirements, prerequisites, test procedures and the criteria for test pass.

The tests should then be automated using trace buffers and asserting the event sequence (???????? huh)

## Kernel
| ID    | Requirement |
| --- | --- |
| KERNEL-001 | The kernel shall check that the stack size and alignment conforms to the ABI requirements during compile time. |
| KERNEL-001.1 | The kernel shall not compile if any compile-time validations have failed. |
| KERNEL-001.2 | The kernel shall enforce a minimum kernel stack size requirement during compile time. |
| KERNEL-001.3 | The kernel shall enforce a minimum per-task stack size requirement during compile time. |


## Timer
| ID    | Requirement |
| --- | --- |
| TIMER-001 | The kernel shall provide a periodic timer signal in the form of an interrupt. |

## Tasks

| ID    | Requirement |
| --- | --- |
| TASK-001 | The kernel shall allow applications to create tasks. |
| TASK-001.1 | Applications shall be provided a handle to access created tasks after creation. |
| TASK-001.2 | Applications shall be provided a NULL pointer for a failed task creation. |
| TASK-001.3 | A newly created task shall have a valid context that is executable. |
| TASK-001.4 | A newly created task shall immediately be elegible for scheduling. |
| TASK-001.5 | Task creation shall fail if the maximum number of tasks have been reached. |
| TASK-002 | Task shall start executing at the entry point provided during creation. |
| TASK-002.1 | Task shall shall fail if the entry point provided is a NULL pointer. |
| TASK-003 | A deleted task shall release resources such that a new task created afterwards could reuse the released resources. |

## Scheduler
| ID    | Requirement |
| --- | --- |
| SCHED-001 | The kernel shall execute no more than 1 task at any point. |

## Context Switch
| ID    | Requirement |
| --- | --- |
| CTXSW-001 | A preempted task shall retain its context before being resumed. |
