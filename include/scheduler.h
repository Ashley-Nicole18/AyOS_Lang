#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdbool.h>

// SYSTEM CONSTANTS

#define MAX_PROCESSES 100
#define MAX_SEGMENTS (3 * MAX_PROCESSES + 1)

// DATA STRUCTURES

// process control block
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
} PCB;

// single execution interval in the Gantt chart

typedef struct {
    int pid;
    int start_time;
    int end_time;
    bool idle;
} GanttSegment;

// result produced by a scheduling algorithm
typedef struct {
    int completion_time[MAX_PROCESSES];
    GanttSegment segments[MAX_SEGMENTS];
    int segment_count;
} ScheduleResult;

// INPUT MODULE

int load_processes(
    const char *filename,
    PCB processes[],
    int capacity
);

// CPU SCHEDULING ALGORITHMS

int fcfs(
    const PCB processes[],
    int count,
    ScheduleResult *result
);

int sjf(
    const PCB processes[],
    int count,
    ScheduleResult *result
);

int srtf(
    const PCB processes[],
    int count,
    ScheduleResult *result
);

// SHARED SCHEDULING UTILITIES
int add_segment(
    ScheduleResult *result,
    int pid,
    int start_time,
    int end_time,
    bool idle
);

// OUTPUT MODULE
void print_gantt(
    const ScheduleResult *result
);

void print_results(
    const PCB processes[],
    int count,
    const ScheduleResult *result
);

#endif





