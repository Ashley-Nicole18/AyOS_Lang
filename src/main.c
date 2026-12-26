
#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Displays instructions for using AyOS_Lang.
 */
static void print_usage(const char *program_name)
{
    printf("AyOS_Lang - CPU Scheduling Simulator\n\n");

    printf("Usage:\n");
    printf("  %s <algorithm> <input_file>\n\n", program_name);

    printf("Available algorithms:\n");
    printf("  fcfs  - First-Come, First-Served\n");
    printf("  sjf   - Shortest Job First\n");
    printf("  srtf  - Shortest Remaining Time First\n");
    printf("  all   - Run all three algorithms\n\n");

    printf("Example:\n");
    printf("  %s fcfs processes.txt\n", program_name);
}

/*
 * Executes one scheduling algorithm and displays its results.
 */
static int run_algorithm(
    const char *algorithm_name,
    int (*scheduler)(
        const PCB[],
        int,
        ScheduleResult *
    ),
    const PCB processes[],
    int count
)
{
    /* Initialize an empty scheduling result */
    ScheduleResult result = {0};

    /* Execute the selected scheduling algorithm */
    if (scheduler(processes, count, &result) != 0) {
        fprintf(
            stderr,
            "Error: %s scheduling failed.\n",
            algorithm_name
        );

        return EXIT_FAILURE;
    }

    /* Display the scheduling results */
    printf("\n========================================\n");
    printf("%s Scheduling\n", algorithm_name);
    printf("========================================\n");

    print_gantt(&result);
    print_results(processes, count, &result);

    return EXIT_SUCCESS;
}

/*
 * Main entry point of the AyOS_Lang simulator.
 */
int main(int argc, char *argv[])
{
    /* Handle the help command */
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        print_usage(argv[0]);
        return EXIT_SUCCESS;
    }

    /* Validate the number of command-line arguments */
    if (argc != 3) {
        fprintf(stderr, "Error: Invalid arguments.\n");
        print_usage(argv[0]);

        return EXIT_FAILURE;
    }

    const char *algorithm = argv[1];
    const char *filename = argv[2];

    /* Validate the requested scheduling algorithm */
    if (strcmp(algorithm, "fcfs") != 0 &&
        strcmp(algorithm, "sjf") != 0 &&
        strcmp(algorithm, "srtf") != 0 &&
        strcmp(algorithm, "all") != 0) {

        fprintf(
            stderr,
            "Error: Unknown algorithm '%s'.\n",
            algorithm
        );

        print_usage(argv[0]);

        return EXIT_FAILURE;
    }

    /* Allocate storage for process records */
    PCB processes[MAX_PROCESSES];

    /* Load processes from the input file */
    int count = load_processes(
        filename,
        processes,
        MAX_PROCESSES
    );

    /* Validate the input module's returned process count */
    if (count <= 0 || count > MAX_PROCESSES) {
        fprintf(stderr, "Error: Failed to load processes.\n");
        return EXIT_FAILURE;
    }

    /* Run the selected scheduling algorithm */
    if (strcmp(algorithm, "fcfs") == 0) {
        return run_algorithm(
            "FCFS", fcfs, processes, count
        );
    }

    if (strcmp(algorithm, "sjf") == 0) {
        return run_algorithm(
            "SJF", sjf, processes, count
        );
    }

    if (strcmp(algorithm, "srtf") == 0) {
        return run_algorithm(
            "SRTF", srtf, processes, count
        );
    }

    /* Run all three algorithms */
    if (run_algorithm("FCFS", fcfs, processes, count)
        != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (run_algorithm("SJF", sjf, processes, count)
        != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (run_algorithm("SRTF", srtf, processes, count)
        != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
