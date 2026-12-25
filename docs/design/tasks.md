
The diagram describes possible task states and the events required to transition between states:

```mermaid
stateDiagram-v2
    UNUSED --> READY: create
    READY --> RUNNING: dispatch
    RUNNING --> READY: yield
    READY --> SUSPENDED: suspend
    SUSPENDED --> READY: resume
    RUNNING --> SUSPENDED: suspend
    RUNNING --> BLOCKED: wait
    BLOCKED --> READY: event
    RUNNING --> TERMINATED: exit
    TERMINATED --> UNUSED: reclaim
```