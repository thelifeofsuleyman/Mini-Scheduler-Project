/**
 * @file processor.h
 * @brief Utility functions for array manipulation in the resource allocation system.
 *
 * This header defines a collection of helper functions for operating on integer arrays,
 * providing capabilities for searching, element management, and priority-based ordering.
 */

#ifndef PROCESSOR_H
#define PROCESSOR_H

/**
 * @brief Determines whether an element exists within an array.
 * 
 * @param array Pointer to the target integer array.
 * @param length Number of elements in the array.
 * @param element Element to locate.
 * @return 1 if element exists in array, 0 if not found.
 */
// Searches array for specified element, returns 1 if found, 0 otherwise.
int is_element_present(const int *array, int length, int element);

/**
 * @brief Eliminates the first instance of a specified value from an array.
 * 
 * @param array Pointer to the target integer array.
 * @param length Pointer to array length variable; automatically decremented after removal.
 * @param element Element to be removed.
 */
// Finds and deletes first instance of element from array, adjusts length accordingly.
void eliminate_occurrence(int *array, int *length, int element);

/**
 * @brief Inserts an element into array with ascending priority sort order.
 * 
 * @param array Double pointer to the array for modification.
 * @param count Pointer to element count; automatically incremented after insertion.
 * @param element Value to be inserted.
 */
// Appends element to array, then sorts collection in ascending priority order.
void insert_with_priority(int **array, int *count, int element);

/**
 * @brief Inserts an element into array with descending importance sort order.
 * 
 * @param array Double pointer to the array for modification.
 * @param count Pointer to element count; automatically incremented after insertion.
 * @param element Value to be inserted.
 */
// Appends element to array, then sorts collection in descending importance order.
void insert_by_importance(int **array, int *count, int element);

#endif