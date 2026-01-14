#include "workload.h"
#include "sorting.h"
#include <stddef.h>

// Reference to array for sorting
static WorkloadItem *item_array = NULL;

// Store array reference for sort operations
void set_sorting_context(WorkloadItem *items) {
    item_array = items;
}

// Sort by priority (min->max) and pid (max->min)
int cmp_asc(const void *a, const void *b) {
    int idx1 = *(const int *)a, idx2 = *(const int *)b;
    const WorkloadItem *w1 = &item_array[idx1];
    const WorkloadItem *w2 = &item_array[idx2];
    if (w1->prio != w2->prio) return w1->prio - w2->prio;
    return w2->pid - w1->pid;
}

// Sort by priority (max->min) and pid (max->min) 
int cmp_desc(const void *a, const void *b) {
    int idx1 = *(const int *)a, idx2 = *(const int *)b;
    const WorkloadItem *w1 = &item_array[idx1];
    const WorkloadItem *w2 = &item_array[idx2];
    if (w1->prio != w2->prio) return w2->prio - w1->prio;
    return w2->pid - w1->pid;
}
