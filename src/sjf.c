
#include "scheduler.h"
#include <limits.h>
#include <stddef.h>

/*
 * Implements nonpreemptive Shortest Job First scheduling.
 *
 * - Selects the shortest arrived CPU burst, resolving ties using the lower PID
 * - Executes processes until completion and records execution intervals, idle intervals, and completion times.
 *
 * Returns:
 * 0 - Success
 * 1 - Scheduling error
 *
 * Owner: Option B
 */

int sjf(const PCB processes[], int count, ScheduleResult *result)
{
    // validate scheduling parameters
    if (processes == NULL || result == NULL || count <= 0 || count > MAX_PROCESSES)
    {
        return 1;
    }

    // validate individual process values
    for (int i = 0; i < count; i++)
    {
        if (processes[i].arrival_time < 0 || processes[i].burst_time <= 0)
        {
            return 1;
        }
    }

    // initialize scheduling result
    *result = (ScheduleResult){0};

    // track completed processes
    bool finished[MAX_PROCESSES] = {false};

    int current_time = 0;
    int completed = 0;

    // schedule until all processes are completed
    while (completed < count)
    {
        int selected = -1;

        for (int i = 0; i < count; i++)
        {
            // check if process is ready and unfinished
            if (processes[i].arrival_time <= current_time && !finished[i])
            {

                // select the shortest eligible burst and resolve ties
                if (selected == -1 || processes[i].burst_time < processes[selected].burst_time ||
                    (processes[i].burst_time == processes[selected].burst_time &&
                     processes[i].pid < processes[selected].pid))
                {
                    selected = i;
                }
            }
        }

        // handle cpu idle time
        if (selected == -1)
        {
            int next = -1;

            // find the earliest arriving unfinished process
            for (int i = 0; i < count; i++)
            {
                if (!finished[i])
                {
                    if (next == -1 || processes[i].arrival_time < processes[next].arrival_time)
                    {
                        next = i;
                    }
                }
            }

            // ensure a valid next process exists
            if (next == -1)
            {
                return 1;
            }

            // record idle interval
            if (add_segment(result, 0, current_time, processes[next].arrival_time, true) != 0)
            {
                return 1;
            }

            // advance time to the next process arrival
            current_time = processes[next].arrival_time;

            continue;
        }

        // check for integer overflow
        if (current_time > INT_MAX - processes[selected].burst_time)
        {
            return 1;
        }

        // calculate the execution interval
        int start_time = current_time;
        int end_time = start_time + processes[selected].burst_time;

        // record process execution interval
        if (add_segment(result, processes[selected].pid, start_time, end_time, false) != 0)
        {
            return 1;
        }

        // update current time after execution
        current_time = end_time;

        // store process completion time
        result->completion_time[selected] = current_time;

        // mark the selected process as finished
        finished[selected] = true;

        // increment completed process counter
        completed++;
    }

    return 0;
}
