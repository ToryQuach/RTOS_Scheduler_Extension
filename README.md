# Building a task scheduling system on top of RTOS

## How to use? / APIs
- `schedulerInit() // Initialize the sheduler`
- `schedulerDestroy() // Destroy the scheduler`
- `schedulerAddTask() // Register a new periodic task (task)`
- `schedulerAddJob() // Register a new aperiodic task (job)`

## Implementation plan:
- [x] The base scheduling system
- [x] Earliest Deadline First   (EDF)
- [ ] Constant Bandwidth Server (CBS)
- [ ] Stack Resource Policy     (SRP)
- [ ] Multiprocessor Support

## Project log:
The base scheduling system:
- Split into three parts: *the scheduler*, *the dispatcher* and *the release manager*.
- *The scheduler* acts as the central control. Implemented with event-driven architecture where when there're new events, they would be reported back to the scheduler to decide what to do next.
- *The dispatcher* would dispatch job on when is called by the scheduler.
- *The release manager* would periodically send out job from the tasks pool to the scheduler job pool. Done this by using a priority queue sorted by earlist next release time.
- The system supports period tasks (tasks) and aperiodic tasks (jobs).

Earliest Deadline First (EDF):
- Implemented by altering how the scheduler order its jobs.
- This is done by having a priority queue sorted by earliest deadline instead of a static array.