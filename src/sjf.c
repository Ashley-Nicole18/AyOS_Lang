
#include "scheduler.h"
#include <stdio.h>

/*
 * Implements nonpreemptive Shortest Job First scheduling.
 *
 * TODO:
 * - Select the shortest arrived CPU burst.
 * - Resolve ties using the lower PID.
 * - Execute selected processes until completion.
 * - Record execution and idle intervals.
 * - Store process completion times.
 *
 * Owner: Option B
 */
int sjf(
    const PCB processes[],
    int count,
    ScheduleResult *result
)
{
    (void)processes;
    (void)count;
    (void)result;

    fprintf(stderr, "SJF is not implemented yet.\n");

    return 1;
}
