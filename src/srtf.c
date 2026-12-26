
#include "scheduler.h"
#include <stdio.h>

/*
 * Implements Shortest Remaining Time First scheduling.
 *
 * TODO:
 * - Track remaining CPU burst times.
 * - Select the shortest remaining arrived process.
 * - Resolve ties using the lower PID.
 * - Handle process preemption.
 * - Record execution and idle intervals.
 * - Store process completion times.
 *
 * Owner: Option C
 */
int srtf(
    const PCB processes[],
    int count,
    ScheduleResult *result
)
{
    (void)processes;
    (void)count;
    (void)result;

    fprintf(stderr, "SRTF is not implemented yet.\n");

    return 1;
}
