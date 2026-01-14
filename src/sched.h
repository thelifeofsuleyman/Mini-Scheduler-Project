/**
 * @file sched.h
 * @brief Task scheduling interface for organizing and executing job items.
 *
 * This header defines the interface for the task scheduler module, which is responsible
 * for efficiently allocating resources to jobs and managing their execution cycles.
 */

 /**
    * @brief Executes the scheduling algorithm on the provided task items.
    *
    * This function implements a priority-based scheduler that distributes computing resources
    * among competing tasks according to their requirements and priorities.
    *
    * @param tasks Pointer to an array of TaskItem structures to be processed.
    * @param task_count The total number of tasks in the scheduling queue.
    */
#ifndef SCHED_H
#define SCHED_H

#include "workload.h"

void run_scheduler(WorkloadItem *jobs, int job_count);

#endif