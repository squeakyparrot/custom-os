# Software Requiremenets Specification
> [!WARNING]
> Heavily WIP

Bidirectional Traceability 
https://swehb.nasa.gov/spaces/SWEHBVC/pages/50888903/SWE-052+-+Bidirectional+Traceability

TODO: For each task there should be a detailed description of the requirements, prerequisites, test procedures and the criteria for test pass.

The tests should then be automated using trace buffers and asserting the event sequence (???????? huh)

## List
| ID    | Requirement |
| --- | --- |
| LIST-001 | The list module shall provide an interface to initialise a list supplied by the caller. |
| LIST-001.1 | Upon initialisation, the list shall contain zero items. |
| LIST-002 | The list module shall provide an interface to initialise an item supplied by the caller. |
| LIST-002.1 | Upon initialisation, the list item shall be unlinked (does not belong to any list). |
| LIST-002.2 | The list module shall support inserting an unlinked item into a list.
| LIST-002.3 | Upon successful insertion, the item count of the list should increment by 1. |
| LIST-002.4 | Upon successful insertion, the inserted item should contain a reference to its containing list. |
| LIST-002.5 | Upon sorted insertion, the order of the item sorting values shall be maintained in ascending order. |
| LIST-002.6 | Upon round-robin insertion, the item shall oreserve the round-robin order of existing items by inserting immediately before the current travel index. |
| LIST-003 | The list module shall provide an interface to remove an item supplied by the caller from a list. |
| LIST-003.1 | Upon successful removal, the item count of the list should decrement by 1.  |
| LIST-003.2 | Upon successful removal, the inserted item should no longer reference its  previous containing list. |
| LIST-003.3 | Upon removal, the list module should return the number of remaining items. |

> [!WARNING]
> The below requirements currently do not have an associated unit or integration test. They are to be rewritten. 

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
