#include <stdio.h>
#include <stdlib.h>
#include "workload.h"
#include "sched.h"

// Main program entry point
int main(int argc, char **argv) {
    // Verify command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <workload-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WorkloadItem *items = NULL; // Pointer for workload data
    // Load workload from specified file
    int nproc = load_workload(argv[1], &items);
    if (nproc <= 0) {
        return EXIT_FAILURE; // Exit if loading failed
    }

    run_scheduler(items, nproc); // Execute scheduler with loaded workload
    free(items); // Release allocated memory
    return EXIT_SUCCESS; // Report successful completion
}