<CodeBlock language="markdown" editable>
# AyOS_Lang Development Guidelines

Shared Interfaces
All developers must use include/scheduler.h.

Do not modify shared structures or function signatures
without discussing the change with the team.
Process Records
- Use the existing PCB structure.
- Preserve the original process array.
- Store all four required process fields.
- Process identifiers must be unique.
- Arrival time must be nonnegative.
- Burst time must be positive.
- Priority must be stored but not used by Part 1 algorithms.
Input Validation
The input module must:
- Handle missing and unreadable files.
- Reject empty files.
- Reject malformed process records.
- Reject duplicate PIDs.
- Reject invalid arrival and burst times.
- Reject records beyond MAX_PROCESSES.
- Prevent integer overflow during scheduling.
- Return a positive process count on success.
- Return a negative value on failure.
The foundation assumes four whitespace-separated
integers per nonempty line.
Scheduling Algorithms
All schedulers must:
- Accept the original PCB array without modifying it.
- Consider only processes that have arrived.
- Resolve scheduling ties using the lower PID.
- Begin the timeline at zero.
- Explicitly record idle intervals.
- Record execution intervals using add_segment().
- Check the return value of add_segment().
- Store completion times using original array indices.
- Return zero on success and a nonzero value on failure.
The caller provides a freshly initialized ScheduleResult.
Output Module
The output module must:
- Print each Gantt chart interval.
- Clearly distinguish idle intervals from processes.
- Calculate and display PID, AT, BT, WT and TAT.
- Display average waiting and turnaround times.
- Avoid modifying the original process data or results.
Implementation Limits
The current foundation supports:
- Up to MAX_PROCESSES process records.
- Up to MAX_SEGMENTS compressed Gantt chart segments.
- Integer arrival, burst and completion times.
- A single CPU and one CPU burst per process.
Input validation must ensure completion time arithmetic
fits within the supported integer range.

Use a sufficiently wide type when calculating totals
and averages.
Build and Testing
Before submitting a pull request:

make clean
make
make test

All builds must complete without compiler warnings.

Test assigned modules using normal and edge-case inputs.
Git Workflow
1. Update the main branch.
2. Create a feature branch.
3. Implement the assigned module.
4. Test the changes.
5. Commit using your own GitHub identity.
6. Push the feature branch.
7. Open a pull request.
8. Request peer review before merging.
Do not commit generated executables or object files.
Sample Runs
Each algorithm owner must save a real program output
after the required modules are integrated.
Defense Preparation
Every team member must understand all modules,
regardless of their individual ownership.
</CodeBlock>