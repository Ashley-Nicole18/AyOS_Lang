#include "scheduler.h"
#include "arrival_order.h"
#include <limits.h>

/*
 * Implements First-Come, First-Served scheduling.
 *
 * Processes execute according to arrival time.
 * Ties are resolved using the lower PID.
 *
 * Owner: Option A
 */
int fcfs(
    const PCB processes[],
    int count,
    ScheduleResult *result
)
{
    /* Validate function arguments */
    if (!processes || !result ||
        count <= 0 || count > MAX_PROCESSES) {
        return 1;
    }

    /* Sort process indices without modifying the PCB array */
    int order[MAX_PROCESSES];
    arrival_order(processes, count, order);

    /* Begin the CPU timeline at zero */
    int current_time = 0;

    for (int i = 0; i < count; i++) {
        int index = order[i];
        const PCB *p = &processes[index];

        /* Validate arrival and burst times */
        if (p->arrival_time < 0 || p->burst_time <= 0) {
            return 1;
        }

        /* Record idle time when no process is available */
        if (current_time < p->arrival_time) {
            if (add_segment(
                    result,
                    0,
                    current_time,
                    p->arrival_time,
                    true
                ) != 0) {
                return 1;
            }

            current_time = p->arrival_time;
        }

        /* Prevent integer overflow */
        if (p->burst_time > INT_MAX - current_time) {
            return 1;
        }

        /* Execute the process until completion */
        int end_time = current_time + p->burst_time;

        /* Record the execution interval */
        if (add_segment(
                result,
                p->pid,
                current_time,
                end_time,
                false
            ) != 0) {
            return 1;
        }

        /* Store completion time using the original index */
        result->completion_time[index] = end_time;

        /* Advance the CPU timeline */
        current_time = end_time;
    }

    return 0;
}