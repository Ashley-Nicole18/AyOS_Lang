#define _POSIX_C_SOURCE 200809L

#include "scheduler.h"
#include "arrival_order.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Skip whitespace characters.
 */
static char *skip_space(char *s)
{
    while (isspace((unsigned char)*s)) {
        s++;
    }

    return s;
}

/*
 * Parse and validate one process record.
 */
static const char *parse_record(char *s, PCB *p)
{
    int fields[4];

    for (int i = 0; i < 4; i++) {
        char *end;
        errno = 0;

        long value = strtol(s, &end, 10);

        /* Reject missing or malformed integers */
        if (end == s || (*end && !isspace((unsigned char)*end))) {
            return "Expected four whitespace-separated integers";
        }

        /* Reject integers outside the supported range */
        if (errno == ERANGE ||
            value < INT_MIN ||
            value > INT_MAX) {
            return "Integer out of range";
        }

        fields[i] = (int)value;
        s = skip_space(end);
    }

    /* Reject additional fields */
    if (*s) {
        return "Extra data after priority";
    }

    /* Validate arrival time */
    if (fields[1] < 0) {
        return "Arrival time must be nonnegative";
    }

    /* Validate burst time */
    if (fields[2] <= 0) {
        return "Burst time must be positive";
    }

    /* Store the process information */
    *p = (PCB) {
        .pid = fields[0],
        .arrival_time = fields[1],
        .burst_time = fields[2],
        .priority = fields[3]
    };

    return NULL;
}

/*
 * Ensure scheduling completion times fit
 * within the supported integer range.
 */
static bool times_fit(const PCB processes[], int count)
{
    int order[MAX_PROCESSES];
    arrival_order(processes, count, order);

    int current_time = 0;

    for (int i = 0; i < count; i++) {
        const PCB *p = &processes[order[i]];

        /* Account for CPU idle time */
        if (current_time < p->arrival_time) {
            current_time = p->arrival_time;
        }

        /* Prevent integer overflow */
        if (p->burst_time > INT_MAX - current_time) {
            return false;
        }

        current_time += p->burst_time;
    }

    return true;
}

/*
 * Loads and validates process records from an input file.
 *
 * Returns:
 *   Positive process count on success.
 *   Negative value on failure.
 *
 * Owner: Option A
 */
int load_processes(
    const char *filename,
    PCB processes[],
    int capacity
)
{
    /* Validate function arguments */
    if (!filename || !*filename ||
        !processes || capacity <= 0) {
        fprintf(stderr, "Error: Invalid input arguments.\n");
        return -1;
    }

    /* Open the input file */
    FILE *file = fopen(filename, "r");

    if (!file) {
        perror(filename);
        return -1;
    }

    PCB records[MAX_PROCESSES];
    int count = 0;

    size_t line_number = 0;
    size_t size = 0;
    char *line = NULL;
    ssize_t length;

    const char *error = NULL;

    /* Read the input file line by line */
    while ((length = getline(&line, &size, file)) >= 0) {
        line_number++;

        /* Reject unexpected null characters */
        if (memchr(line, 0, (size_t)length)) {
            error = "Unexpected null character";
            break;
        }

        char *start = skip_space(line);

        /* Ignore empty lines */
        if (!*start) {
            continue;
        }

        /* Check process capacity */
        if (count >= capacity ||
            count >= MAX_PROCESSES) {
            error = "Maximum process limit exceeded";
            break;
        }

        /* Parse the current process */
        error = parse_record(start, &records[count]);

        if (error) {
            break;
        }

        /* Check for duplicate process IDs */
        for (int i = 0; i < count; i++) {
            if (records[i].pid == records[count].pid) {
                error = "Duplicate PID detected";
                break;
            }
        }

        if (error) {
            break;
        }

        count++;
    }

    /* Release allocated memory */
    free(line);

    /* Check for file reading errors */
    bool read_failed = ferror(file) || !feof(file);
    int close_status = fclose(file);

    /* Display record validation errors */
    if (error) {
        fprintf(
            stderr,
            "Error: %s, line %zu: %s.\n",
            filename,
            line_number,
            error
        );

        return -1;
    }

    /* Handle file access errors */
    if (read_failed || close_status != 0) {
        fprintf(stderr, "Error: Failed to read file.\n");
        return -1;
    }

    /* Reject empty input files */
    if (count == 0) {
        fprintf(stderr, "Error: Input file is empty.\n");
        return -1;
    }

    /* Validate scheduling time limits */
    if (!times_fit(records, count)) {
        fprintf(
            stderr,
            "Error: Completion time exceeds integer limit.\n"
        );

        return -1;
    }

    /* Copy validated records to the original array */
    memcpy(processes, records, (size_t)count * sizeof *records);

    return count;
}