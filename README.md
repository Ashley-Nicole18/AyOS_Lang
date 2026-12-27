
# AyOS_Lang

AyOS_Lang is an operating system simulator written in C
that demonstrates how an operating system manages
processes and allocates computer resources.

## Team Members

| Member | Role |
|--------|------|
| Ashley Nicole Gellado | Team Leader / Developer |
| Mary Shifra Mindy Lopez | Developer |
| Atheena Ashley Pineda | Developer |

## Module Ownership

| Module | Owner |
|--------|-------|
| Project Foundation | Ashley Nicole Gellado |
| FCFS and Input Management | [Assigned Member] |
| SJF and Output Management | [Assigned Member] |
| SRTF and System Testing | [Assigned Member] |

## Laboratory Project 1: CPU Scheduling

The first milestone focuses on implementing three CPU
scheduling algorithms:

- First-Come, First-Served (FCFS)
- Shortest Job First (SJF)
- Shortest Remaining Time First (SRTF)

The simulator accepts process records from an input file
and will generate a text-based Gantt chart, waiting times,
turnaround times, and their averages.

### Development Status

- [x] Project structure
- [x] Shared PCB and scheduling interfaces
- [x] Shared scheduling utilities
- [x] Command-line interface
- [x] Makefile
- [x] Scheduler utility unit tests
- [ ] Input management
- [ ] FCFS scheduling
- [ ] SJF scheduling
- [ ] SRTF scheduling
- [ ] Gantt chart and results output
- [ ] Integration and system testing
- [ ] Sample runs
- [ ] Version v1 release

## System Requirements

- Ubuntu or Windows Subsystem for Linux (WSL)
- GCC
- GNU Make
- Git

## Building the Program

From the repository root:

    make

To remove generated build files:

    make clean

To perform a clean rebuild:

    make clean
    make

## Running the Program

Display usage instructions:

    ./os_sim --help

Run FCFS:

    ./os_sim fcfs processes.txt

Run SJF:

    ./os_sim sjf processes.txt

Run SRTF:

    ./os_sim srtf processes.txt

Run all scheduling algorithms:

    ./os_sim all processes.txt

Note: Scheduling and input/output modules remain
unfinished during the foundation stage.

## Input File Format

Each process is represented by four whitespace-separated
integers:

    PID ArrivalTime BurstTime Priority

Example:

    1 0 5 2
    2 1 3 1
    3 2 8 3
    4 3 6 2

Process identifiers must be unique.
Arrival times must be nonnegative.
Burst times must be positive.

Priority is stored but is not used by FCFS, SJF, or SRTF.

## Scheduling Rules

- FCFS selects the earliest-arriving process.
- SJF selects the shortest arrived CPU burst
  and executes it until completion.
- SRTF selects the shortest remaining CPU burst
  and supports preemption.
- Scheduling ties are resolved using the lower PID.
- The CPU remains idle when no process is available.
- Idle intervals are recorded in the Gantt chart.

## Scheduling Metrics

Turnaround Time:

    TAT = Completion Time - Arrival Time

Waiting Time:

    WT = Turnaround Time - Burst Time

Average waiting and turnaround times are calculated
across all processes.

## Project Structure

    AyOS_Lang/
    |-- include/
    |   `-- scheduler.h
    |-- src/
    |   |-- main.c
    |   |-- input.c
    |   |-- fcfs.c
    |   |-- sjf.c
    |   |-- srtf.c
    |   |-- output.c
    |   `-- scheduler_utils.c
    |-- tests/
    |-- samples/
    |-- processes.txt
    |-- Makefile
    |-- .gitignore
    `-- README.md

## Testing

Run the shared scheduler utility tests:

    make test

Additional algorithm tests will be added during
module implementation.

## Sample Runs

Completed sample runs will be stored in samples/:

- samples/fcfs.txt
- samples/sjf.txt
- samples/srtf.txt

## Development Guidelines

- Each member develops their assigned module
  on a separate Git branch.
- All modules must follow include/scheduler.h.
- The original PCB array must remain unchanged.
- Completion times must use original array indices.
- All Gantt chart intervals must use add_segment().
- Idle intervals must be explicitly recorded.
- Every module must compile without warnings.
- Changes must be reviewed before merging into main.
