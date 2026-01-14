#include "processor.h"
#include "sorting.h"
#include <stdlib.h>
#include <string.h>

// Add element to array and sort using descending comparator
void insert_by_importance(int **arr, int *count, int element) {
    (*arr)[(*count)++] = element;
    qsort(*arr, *count, sizeof(**arr), cmp_desc);
}

// Find if element exists in array - return 1 if found, 0 otherwise
int is_element_present(const int *arr, int length, int element) {
    int idx;
    for (idx = 0; idx < length; ++idx) {
        if (arr[idx] == element) {
            return 1;
        }
    }
    return 0;
}

// Delete first occurrence of target from array and update size
void eliminate_occurrence(int *arr, int *length, int target) {
    int pos;
    for (pos = 0; pos < *length; ++pos) {
        if (arr[pos] == target) {
            // Shift elements to fill the gap
            const int remaining = (*length) - pos - 1;
            if (remaining > 0) {
                memmove(&arr[pos], &arr[pos + 1], remaining * sizeof(*arr));
            }
            (*length)--;
            break;
        }
    }
}

// Add element to array and sort using ascending comparator
void insert_with_priority(int **arr, int *count, int element) {
    (*arr)[(*count)++] = element;
    qsort(*arr, *count, sizeof(**arr), cmp_asc);
}