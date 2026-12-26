
#include "scheduler.h"
#include <stdio.h>

/*
 * Displays the text-based Gantt chart.
 *
 * TODO: Format execution and idle intervals.
 *
 * Owner: Option B
 */
void print_gantt(const ScheduleResult *result)
{
    (void)result;

    fprintf(stderr, "Gantt chart output is not implemented yet.\n");
}

/*
 * Displays scheduling metrics and averages.
 *
 * TODO:
 * - Calculate turnaround time.
 * - Calculate waiting time.
 * - Calculate average WT and TAT.
 * - Print the results table.
 *
 * Owner: Option B
 */
void print_results(
    const PCB processes[],
    int count,
    const ScheduleResult *result
)
{
    (void)processes;
    (void)count;
    (void)result;

    fprintf(stderr, "Results output is not implemented yet.\n");
}
