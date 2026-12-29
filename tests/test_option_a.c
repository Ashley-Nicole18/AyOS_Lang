#include "scheduler.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Test normal FCFS scheduling */
static void test_fcfs_normal(void)
{
    PCB processes[] = {
        {1, 0, 5, 2},
        {2, 1, 3, 1},
        {3, 2, 8, 3},
        {4, 3, 6, 2}
    };

    ScheduleResult result = {0};

    assert(fcfs(processes, 4, &result) == 0);

    assert(result.completion_time[0] == 5);
    assert(result.completion_time[1] == 8);
    assert(result.completion_time[2] == 16);
    assert(result.completion_time[3] == 22);

    assert(result.segment_count == 4);

    printf("PASS: Normal FCFS scheduling\n");
}

/* Test lower PID tie-breaking */
static void test_fcfs_tie(void)
{
    PCB processes[] = {
        {3, 0, 4, 1},
        {1, 0, 2, 2},
        {2, 0, 3, 3}
    };

    ScheduleResult result = {0};

    assert(fcfs(processes, 3, &result) == 0);

    assert(result.segments[0].pid == 1);
    assert(result.segments[1].pid == 2);
    assert(result.segments[2].pid == 3);

    assert(result.completion_time[0] == 9);
    assert(result.completion_time[1] == 2);
    assert(result.completion_time[2] == 5);

    printf("PASS: Lower PID tie-breaking\n");
}

/* Test CPU idle intervals */
static void test_fcfs_idle(void)
{
    PCB processes[] = {
        {1, 3, 4, 2},
        {2, 10, 2, 1}
    };

    ScheduleResult result = {0};

    assert(fcfs(processes, 2, &result) == 0);

    assert(result.segment_count == 4);

    assert(result.segments[0].idle == true);
    assert(result.segments[0].start_time == 0);
    assert(result.segments[0].end_time == 3);

    assert(result.segments[2].idle == true);
    assert(result.segments[2].start_time == 7);
    assert(result.segments[2].end_time == 10);

    assert(result.completion_time[0] == 7);
    assert(result.completion_time[1] == 12);

    printf("PASS: CPU idle intervals\n");
}

/* Test unsorted arrival times and PCB preservation */
static void test_fcfs_unsorted(void)
{
    PCB processes[] = {
        {3, 5, 2, 1},
        {1, 0, 4, 2},
        {2, 2, 3, 3}
    };

    PCB original[3];

    memcpy(original, processes, sizeof(processes));

    ScheduleResult result = {0};

    assert(fcfs(processes, 3, &result) == 0);

    assert(result.segments[0].pid == 1);
    assert(result.segments[1].pid == 2);
    assert(result.segments[2].pid == 3);

    assert(result.completion_time[0] == 9);
    assert(result.completion_time[1] == 4);
    assert(result.completion_time[2] == 7);

    assert(memcmp(original, processes, sizeof(processes)) == 0);

    printf("PASS: Unsorted arrivals and PCB preservation\n");
}

/* Test invalid scheduling arguments */
static void test_fcfs_invalid(void)
{
    PCB processes[] = {
        {1, 0, 5, 1}
    };

    ScheduleResult result = {0};

    assert(fcfs(NULL, 1, &result) != 0);
    assert(fcfs(processes, 0, &result) != 0);
    assert(fcfs(processes, 1, NULL) != 0);

    printf("PASS: Invalid scheduling arguments\n");
}

/* Run all FCFS tests */
int main(void)
{
    test_fcfs_normal();
    test_fcfs_tie();
    test_fcfs_idle();
    test_fcfs_unsorted();
    test_fcfs_invalid();

    printf("\nAll FCFS tests passed.\n");

    return 0;
}