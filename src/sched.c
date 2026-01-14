#include "sched.h"
#include "processor.h"
#include "sorting.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TIME 30
#define CPU_CAP 20

void run_scheduler(WorkloadItem *items, int nproc) {
    set_sorting_context(items);

    int *run_queue = calloc(nproc, sizeof *run_queue);
    int *wait_queue = calloc(nproc, sizeof *wait_queue);
    int *run_tmp = calloc(nproc, sizeof *run_queue);
    int *wait_tmp = calloc(nproc, sizeof *wait_queue);

    int running = 0, waiting = 0, cpu_load = 0;
    char output[10][MAX_TIME + 1] = {{0}};

    puts("[===Results===]");
    for (int t = 0; t < MAX_TIME; ++t) {
        int next_run = 0;
        
        // Clean finished processes
        for (int i = 0; i < running; ++i) {
            int pid = run_queue[i];
            if (items[pid].duration >= 0)
                run_tmp[next_run++] = pid;
            else
                cpu_load -= items[pid].prio;
        }
        memcpy(run_queue, run_tmp, next_run * sizeof *run_queue);
        running = next_run;

        // Handle new processes
        for (int i = 0; i < nproc; ++i) {
            if (items[i].ts == t) {
                cpu_load += items[i].prio;
                if (cpu_load <= CPU_CAP) {
                    insert_with_priority(&run_tmp, &next_run, i);
                } else {
                    insert_by_importance(&wait_queue, &waiting, i);
                    cpu_load -= items[i].prio;
                }
            }
        }
        memcpy(run_queue, run_tmp, next_run * sizeof *run_queue);
        running = next_run;
        memcpy(wait_tmp, wait_queue, waiting * sizeof *wait_queue);
        int next_wait = waiting;

        // Try moving waiting processes to running
        for (int j = 0; j < waiting; ++j) {
            int pid = wait_queue[j];
            cpu_load += items[pid].prio;
            if (cpu_load <= CPU_CAP) {
                insert_with_priority(&run_tmp, &next_run, pid);
                eliminate_occurrence(wait_tmp, &next_wait, pid);
            } else {
                cpu_load -= items[pid].prio;
                for (int k = 0; k < running; ++k) {
                    int run_pid = run_queue[k];
                    if (items[run_pid].prio < items[pid].prio) {
                        cpu_load -= items[run_pid].prio;
                        insert_by_importance(&wait_tmp, &next_wait, run_pid);
                        eliminate_occurrence(run_tmp, &next_run, run_pid);
                        if (cpu_load + items[pid].prio <= CPU_CAP) {
                            insert_with_priority(&run_tmp, &next_run, pid);
                            eliminate_occurrence(wait_tmp, &next_wait, pid);
                            cpu_load += items[pid].prio;
                            break;
                        }
                    } else {
                        break;
                    }
                }
                memcpy(run_queue, run_tmp, next_run * sizeof *run_queue);
                running = next_run;
            }
        }
        memcpy(wait_queue, wait_tmp, next_wait * sizeof *wait_queue);
        waiting = next_wait;
        memcpy(run_queue, run_tmp, next_run * sizeof *run_queue);
        running = next_run;

        // Update process states in timeline
        for (int i = 0; i < nproc; ++i) {
            size_t space = MAX_TIME - strlen(output[i]) - 1;
            if (items[i].ts > t)
                strncat(output[i], ".", space);
            else if (is_element_present(run_queue, running, i)) {
                strncat(output[i], "R", space);
                items[i].duration--;
            } else if (is_element_present(wait_queue, waiting, i))
                strncat(output[i], ".", space);
            else
                strncat(output[i], "_", space);
        }
    }

    // Output final timeline
    for (int i = 0; i < 10; ++i) {
        if (output[i][0] == '\0') break;
        printf("%d\t%s\n", i, output[i]);
    }

    free(run_queue);
    free(wait_queue);
    free(run_tmp);
    free(wait_tmp);
}
