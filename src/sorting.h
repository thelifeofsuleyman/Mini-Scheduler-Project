/**
 * @file sorting.h
 * @brief Declarations for sorting functions and context setup for WorkloadItem arrays.
 *
 * This header provides function prototypes for setting up the sorting context
 * and comparison functions for ascending and descending order, intended for use
 * with arrays of WorkloadItem structures.
 */

#ifndef SORTING_H
#define SORTING_H

#include "workload.h"

// Initialize sorting with WorkloadItem array
void set_sorting_context(WorkloadItem *items);

// Compare items by ascending priority, then descending pid
int cmp_asc(const void *a, const void *b);

// Compare items by descending priority, then descending pid
int cmp_desc(const void *a, const void *b);

#endif
