#include "scheduler.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>

//helper function to verify a gantt chart segment
static void assert_segment(
    const ScheduleResult *result,
    int index,
    int pid,
    int start_time,
    int end_time,
    bool idle
)
{
    assert(index >= 0 && index < result->segment_count);
    assert(result->segments[index].pid == pid);
    assert(result->segments[index].start_time == start_time);
    assert(result->segments[index].end_time == end_time);
    assert(result->segments[index].idle == idle);
}

//test 1: basic sjf scheduling
static void test_sjf_basic(void)
{
    PCB processes[] = {
        {1, 0, 5, 1},
        {2, 0, 3, 1},
        {3, 0, 2, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 3, &result) == 0);
    assert(result.segment_count == 3);

    assert_segment(&result, 0, 3, 0, 2, false);
    assert_segment(&result, 1, 2, 2, 5, false);
    assert_segment(&result, 2, 1, 5, 10, false);

    assert(result.completion_time[0] == 10);
    assert(result.completion_time[1] == 5);
    assert(result.completion_time[2] == 2);

    puts("PASS: Basic SJF scheduling");
}

//test 2: different arrival times
static void test_sjf_arrival(void)
{
    PCB processes[] = {
        {1, 0, 5, 1},
        {2, 1, 3, 1},
        {3, 2, 8, 1},
        {4, 3, 6, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 4, &result) == 0);
    assert(result.segment_count == 4);

    assert_segment(&result, 0, 1, 0, 5, false);
    assert_segment(&result, 1, 2, 5, 8, false);
    assert_segment(&result, 2, 4, 8, 14, false);
    assert_segment(&result, 3, 3, 14, 22, false);

    assert(result.completion_time[0] == 5);
    assert(result.completion_time[1] == 8);
    assert(result.completion_time[2] == 22);
    assert(result.completion_time[3] == 14);

    puts("PASS: Different arrival times");
}

//test 3: lower pid tie-breaking
static void test_sjf_tie(void)
{
    PCB processes[] = {
        {9, 0, 4, 1},
        {3, 0, 4, 1},
        {5, 0, 4, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 3, &result) == 0);
    assert(result.segment_count == 3);

    assert_segment(&result, 0, 3, 0, 4, false);
    assert_segment(&result, 1, 5, 4, 8, false);
    assert_segment(&result, 2, 9, 8, 12, false);

    assert(result.completion_time[0] == 12);
    assert(result.completion_time[1] == 4);
    assert(result.completion_time[2] == 8);

    puts("PASS: Lower PID tie-breaking");
}

//test 4: initial cpu idle time
static void test_sjf_initial_idle(void)
{
    PCB processes[] = {
        {1, 5, 3, 1},
        {2, 2, 4, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 2, &result) == 0);
    assert(result.segment_count == 3);

    assert_segment(&result, 0, 0, 0, 2, true);
    assert_segment(&result, 1, 2, 2, 6, false);
    assert_segment(&result, 2, 1, 6, 9, false);

    assert(result.completion_time[0] == 9);
    assert(result.completion_time[1] == 6);

    puts("PASS: Initial CPU idle time");
}

//test 5: intermediate cpu idle time
static void test_sjf_intermediate_idle(void)
{
    PCB processes[] = {
        {1, 0, 3, 1},
        {2, 7, 2, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 2, &result) == 0);
    assert(result.segment_count == 3);

    assert_segment(&result, 0, 1, 0, 3, false);
    assert_segment(&result, 1, 0, 3, 7, true);
    assert_segment(&result, 2, 2, 7, 9, false);

    assert(result.completion_time[0] == 3);
    assert(result.completion_time[1] == 9);

    puts("PASS: Intermediate CPU idle time");
}

//test 6: non-preemptive behavior
static void test_sjf_nonpreemptive(void)
{
    PCB processes[] = {
        {1, 0, 8, 1},
        {2, 1, 2, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 2, &result) == 0);
    assert(result.segment_count == 2);

    assert_segment(&result, 0, 1, 0, 8, false);
    assert_segment(&result, 1, 2, 8, 10, false);

    assert(result.completion_time[0] == 8);
    assert(result.completion_time[1] == 10);

    puts("PASS: Non-preemptive behavior");
}

//test 7: single process
static void test_sjf_single(void)
{
    PCB processes[] = {
        {7, 0, 4, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 1, &result) == 0);
    assert(result.segment_count == 1);

    assert_segment(&result, 0, 7, 0, 4, false);

    assert(result.completion_time[0] == 4);

    puts("PASS: Single process");
}

//test 8: invalid scheduling parameters and values
static void test_sjf_invalid(void)
{
    PCB processes[] = {
        {1, 0, 5, 1}
    };

    PCB invalid_arrival[] = {
        {1, -1, 5, 1}
    };

    PCB zero_burst[] = {
        {1, 0, 0, 1}
    };

    PCB negative_burst[] = {
        {1, 0, -3, 1}
    };

    ScheduleResult result = {0};

    //verify invalid pointers
    assert(sjf(NULL, 1, &result) == 1);
    assert(sjf(processes, 1, NULL) == 1);

    //verify invalid process counts
    assert(sjf(processes, 0, &result) == 1);
    assert(sjf(processes, -1, &result) == 1);
    assert(sjf(processes, MAX_PROCESSES + 1, &result) == 1);

    //verify invalid process values
    assert(sjf(invalid_arrival, 1, &result) == 1);
    assert(sjf(zero_burst, 1, &result) == 1);
    assert(sjf(negative_burst, 1, &result) == 1);

    puts("PASS: Invalid scheduling parameters and values");
}

//test 9: integer overflow protection
static void test_sjf_overflow(void)
{
    PCB overflow[] = {
        {1, INT_MAX - 2, 3, 1}
    };

    PCB valid_limit[] = {
        {1, INT_MAX - 2, 2, 1}
    };

    ScheduleResult result = {0};
    ScheduleResult limit_result = {0};

    assert(sjf(overflow, 1, &result) == 1);

    assert(sjf(valid_limit, 1, &limit_result) == 0);
    assert(limit_result.completion_time[0] == INT_MAX);

    puts("PASS: Integer overflow protection");
}

//test 10: original process array preservation
static void test_sjf_preservation(void)
{
    PCB processes[] = {
        {5, 0, 6, 2},
        {2, 0, 2, 3},
        {8, 1, 4, 1}
    };

    const PCB original[] = {
        {5, 0, 6, 2},
        {2, 0, 2, 3},
        {8, 1, 4, 1}
    };

    ScheduleResult result = {0};

    assert(sjf(processes, 3, &result) == 0);

    for (int i = 0; i < 3; i++) {
        assert(processes[i].pid == original[i].pid);
        assert(processes[i].arrival_time == original[i].arrival_time);
        assert(processes[i].burst_time == original[i].burst_time);
        assert(processes[i].priority == original[i].priority);
    }

    puts("PASS: Original process array preservation");
}

//run all sjf unit tests
int main(void)
{
    test_sjf_basic();
    test_sjf_arrival();
    test_sjf_tie();
    test_sjf_initial_idle();
    test_sjf_intermediate_idle();
    test_sjf_nonpreemptive();
    test_sjf_single();
    test_sjf_invalid();
    test_sjf_overflow();
    test_sjf_preservation();

    puts("\nAll SJF tests passed.");

    return 0;
}