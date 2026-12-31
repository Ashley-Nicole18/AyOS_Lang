#ifndef ARRIVAL_ORDER_H
#define ARRIVAL_ORDER_H

#include "scheduler.h"

/*
 * Sort process indices by arrival time.
 * Resolve ties using the lower PID.
 * Preserve the original PCB array.
 */
static void arrival_order(
    const PCB processes[],
    int count,
    int order[]
)
{
    for (int i = 0; i < count; i++) {
        int j = i;

        while (j > 0) {
            const PCB *prev = &processes[order[j - 1]];

            if (prev->arrival_time < processes[i].arrival_time ||
                (prev->arrival_time == processes[i].arrival_time &&
                 prev->pid <= processes[i].pid)) {
                break;
            }

            order[j] = order[j - 1];
            j--;
        }

        order[j] = i;
    }
}

#endif