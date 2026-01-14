#ifndef WORKLOAD_H
#define WORKLOAD_H

// Structure representing a single workload item
typedef struct {
    int  pid;           // Process ID
    int  ppid;          // Parent Process ID
    int  ts;            // Start time
    int  tf;            // Finish time
    int  idle;          // Idle time
    char cmd[64];       // Command name or description
    int  prio;          // Priority
    int  duration;      // Duration of the workload
} WorkloadItem;

// Loads workload items from the specified file path.
// Returns the number of items loaded, or -1 on error.
// On success, *items_out will point to a dynamically allocated array of WorkloadItem.
int load_workload(const char *path, WorkloadItem **items_out);

#endif

