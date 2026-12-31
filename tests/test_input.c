#define _POSIX_C_SOURCE 200809L

#include "scheduler.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/*
 * Create a temporary input file, load its contents,
 * and remove it after testing.
 */
static int test_load(
    const char *data,
    PCB processes[],
    int capacity
)
{
    char filename[] = "/tmp/ayos_test_XXXXXX";

    int fd = mkstemp(filename);
    assert(fd >= 0);

    FILE *file = fdopen(fd, "w");
    assert(file != NULL);

    int written = fputs(data, file);
    assert(written >= 0);

    int closed = fclose(file);
    assert(closed == 0);

    int count = load_processes(
        filename,
        processes,
        capacity
    );

    int removed = unlink(filename);
    assert(removed == 0);

    return count;
}

/* Test valid process records */
static void test_valid_input(void)
{
    PCB processes[MAX_PROCESSES];

    int count = test_load(
        "1 0 5 2\n"
        "2 1 3 1\n"
        "3 2 8 3\n"
        "4 3 6 2\n",
        processes,
        MAX_PROCESSES
    );

    assert(count == 4);

    assert(processes[0].pid == 1);
    assert(processes[0].arrival_time == 0);
    assert(processes[0].burst_time == 5);
    assert(processes[0].priority == 2);

    assert(processes[3].pid == 4);
    assert(processes[3].burst_time == 6);

    printf("PASS: Valid input file\n");
}

/* Test missing input file */
static void test_missing_file(void)
{
    PCB processes[MAX_PROCESSES];

    assert(load_processes(
        "/dev/null/missing.txt",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Missing or inaccessible file\n");
}

/* Test empty input file */
static void test_empty_file(void)
{
    PCB processes[MAX_PROCESSES];

    assert(test_load(
        "",
        processes,
        MAX_PROCESSES
    ) < 0);

    assert(test_load(
        "  \n\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Empty input file\n");
}

/* Test duplicate process identifiers */
static void test_duplicate_pid(void)
{
    PCB processes[MAX_PROCESSES];

    assert(test_load(
        "1 0 5 2\n"
        "1 2 3 1\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Duplicate PID rejection\n");
}

/* Test negative arrival time */
static void test_negative_arrival(void)
{
    PCB processes[MAX_PROCESSES];

    assert(test_load(
        "1 -1 5 2\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Negative arrival time rejection\n");
}

/* Test zero and negative burst times */
static void test_invalid_burst(void)
{
    PCB processes[MAX_PROCESSES];

    assert(test_load(
        "1 0 0 2\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    assert(test_load(
        "1 0 -5 2\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Invalid burst time rejection\n");
}

/* Test malformed process records */
static void test_malformed_input(void)
{
    PCB processes[MAX_PROCESSES];

    /* Non-numeric field */
    assert(test_load(
        "1 abc 5 2\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    /* Missing field */
    assert(test_load(
        "1 0 5\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    /* Extra field */
    assert(test_load(
        "1 0 5 2 9\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Malformed record rejection\n");
}

/* Test maximum process capacity */
static void test_process_limit(void)
{
    PCB processes[MAX_PROCESSES];
    char data[4096];
    size_t offset = 0;

    for (int i = 0; i <= MAX_PROCESSES; i++) {
        int written = snprintf(
            data + offset,
            sizeof(data) - offset,
            "%d 0 1 1\n",
            i + 1
        );

        assert(written > 0);
        assert((size_t)written < sizeof(data) - offset);

        offset += (size_t)written;

        /* Exactly MAX_PROCESSES must be accepted */
        if (i == MAX_PROCESSES - 1) {
            assert(test_load(
                data,
                processes,
                MAX_PROCESSES
            ) == MAX_PROCESSES);
        }
    }

    /* Reject MAX_PROCESSES + 1 records */
    assert(test_load(
        data,
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Maximum process limit\n");
}

/* Test integer overflow protection */
static void test_integer_overflow(void)
{
    PCB processes[MAX_PROCESSES];

    /* Integer outside the supported range */
    assert(test_load(
        "1 0 2147483648 1\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    /* Completion time exceeds INT_MAX */
    assert(test_load(
        "1 2147483647 5 1\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    /* Accumulated burst times exceed INT_MAX */
    assert(test_load(
        "1 0 2147483647 1\n"
        "2 0 1 2\n",
        processes,
        MAX_PROCESSES
    ) < 0);

    printf("PASS: Integer overflow protection\n");
}

/* Run all input validation tests */
int main(void)
{
    test_valid_input();
    test_missing_file();
    test_empty_file();
    test_duplicate_pid();
    test_negative_arrival();
    test_invalid_burst();
    test_malformed_input();
    test_process_limit();
    test_integer_overflow();

    printf("\nAll input validation tests passed.\n");

    return 0;
}