
#include "scheduler.h"
#include <stdio.h>

/*
 * Displays the text-based Gantt chart.
 *
 * Dynamically adjusts cell width, centers process and idle labels, and aligns execution timestamps
 *
 * Owner: Option B
 */

void print_gantt(const ScheduleResult *result)
{
    // validate gantt chart parameters
    if (result == NULL || result->segment_count <= 0 || result->segment_count > MAX_SEGMENTS)
    {
        return;
    }

    // initialize minimum cell width
    int cell_width = 6;

    // determine appropriate cell width
    for (int i = 0; i < result->segment_count; i++)
    {
        int label_length;

        if (result->segments[i].idle)
        {
            label_length = 4;
        }
        else
        {
            label_length = snprintf(NULL, 0, "P%d", result->segments[i].pid);
        }

        int time_length = snprintf(NULL, 0, "%d", result->segments[i].end_time);

        if (label_length + 2 > cell_width)
        {
            cell_width = label_length + 2;
        }

        if (time_length + 1 > cell_width)
        {
            cell_width = time_length + 1;
        }
    }

    // print gantt chart heading
    printf("\nGantt Chart:\n\n");

    // top border
    printf("+");

    for (int i = 0; i < result->segment_count; i++)
    {
        for (int j = 0; j < cell_width; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n");

    // print process and idle labels
    printf("|");

    for (int i = 0; i < result->segment_count; i++)
    {
        char label[32];
        int label_length;

        // determine segment label
        if (result->segments[i].idle)
        {
            label_length = snprintf(label, sizeof(label), "IDLE");
        }
        else
        {
            label_length = snprintf(label, sizeof(label), "P%d", result->segments[i].pid);
        }

        // calculate padding for centering
        int left_padding = (cell_width - label_length) / 2;
        int right_padding = cell_width - label_length - left_padding;

        // print centered label
        printf("%*s%s%*s|", left_padding, "", label, right_padding, "");
    }

    printf("\n");

    // print bottom border
    printf("+");

    for (int i = 0; i < result->segment_count; i++)
    {
        for (int j = 0; j < cell_width; j++)
        {
            printf("-");
        }

        printf("+");
    }
    printf("\n");

    // print initial start time
    printf("%-*d", cell_width + 1, result->segments[0].start_time);

    // print ending time of each segment
    for (int i = 0; i < result->segment_count; i++)
    {
        if (i == result->segment_count - 1)
        {
            printf("%d", result->segments[i].end_time);
        }
        else
        {
            printf("%-*d", cell_width + 1, result->segments[i].end_time);
        }
    }

    printf("\n");
}

/*
 * Displays scheduling metrics and averages.
 *
 * - Calculates waiting and turnaround times using the recorded completion times.
 * - Displays individual process results and averages.
 *
 * Owner: Option B
 */

void print_results(const PCB processes[], int count, const ScheduleResult *result)
{
    // validate output parameters
    if (processes == NULL || result == NULL || count <= 0 || count > MAX_PROCESSES)
    {
        return;
    }

    // initialize metric totals
    double total_waiting_time = 0.0;
    double total_turnaround_time = 0.0;

    // print results table headings
    printf("\nResults: \n\n");

    printf("%-12s%-12s%-12s%-12s%-12s\n", "PID", "AT", "BT", "WT", "TAT");

    printf("------------------------------------------------------------\n");

    // iterate through the original process records
    for (int i = 0; i < count; i++)
    {
        int pid = processes[i].pid;
        int arrival_time = processes[i].arrival_time;
        int burst_time = processes[i].burst_time;
        int completion_time = result->completion_time[i];

        // calculate TAT and WT
        int turnaround_time = completion_time - arrival_time;
        int waiting_time = turnaround_time - burst_time;

        // accumulate metric totals
        total_waiting_time += waiting_time;
        total_turnaround_time += turnaround_time;

        // print individual process results
        printf("%-12d%-12d%-12d%-12d%-12d\n", pid, arrival_time, burst_time, waiting_time, turnaround_time);
    }

    printf("------------------------------------------------------------\n");

    // calculate average waiting and turnaround times
    double average_waiting_time = total_waiting_time / count;
    double average_turnaround_time = total_turnaround_time / count;

    // print average results
    printf("\nAverage Waiting Time: %.2f\n", average_waiting_time);
    printf("Average Turnaround Time: %.2f\n", average_turnaround_time);
}
