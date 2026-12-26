
#include "scheduler.h"
#include <stdio.h>

/*
 * Implements First-Come, First-Served scheduling.
 *
 * TODO:
 * - Select processes according to arrival time.
 * - Resolve ties using the lower PID.
 * - Record execution and idle intervals.
 * - Store process completion times.
 *
 * Owner: Option A
 */
int fcfs(
    const PCB processes[],
    int count,
    ScheduleResult *result
)
{
    (void)processes;
    (void)count;
    (void)result;

    fprintf(stderr, "FCFS is not implemented yet.\n");

    return 1;
}
