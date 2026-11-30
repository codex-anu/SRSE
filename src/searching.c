#include <stdio.h>
#include "searching.h"

/* Linear Search implementation
 * Iterates sequentially from index 0 to n-1.
 * Time Complexity: Best O(1), Average O(n), Worst O(n).
 */
int linearSearch(const Student arr[], int n, int targetId, int *comparisons) {
    if (comparisons == NULL) {
        int dummy = 0;
        comparisons = &dummy;
    }
    *comparisons = 0;

    for (int i = 0; i < n; i++) {
        (*comparisons)++;
        if (arr[i].id == targetId) {
            return i; /* Found at index i */
        }
    }
    return -1; /* Not found */
}

/* Binary Search implementation
 * Requires the student array to be sorted in ascending order by ID.
 * Halves the search space at each iteration.
 * Time Complexity: Best O(1), Average O(log n), Worst O(log n).
 */
int binarySearch(const Student arr[], int n, int targetId, int *comparisons) {
    if (comparisons == NULL) {
        int dummy = 0;
        comparisons = &dummy;
    }
    *comparisons = 0;

    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*comparisons)++;

        if (arr[mid].id == targetId) {
            return mid; /* Match found at index mid */
        } else if (arr[mid].id < targetId) {
            low = mid + 1; /* Target lies in upper half */
        } else {
            high = mid - 1; /* Target lies in lower half */
        }
    }

    return -1; /* Target not found */
}

/* Helper function to swap two Student structures */
static void swapStudent(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

/* Lomuto partition for QuickSort based on Student ID */
static int partition(Student arr[], int low, int high) {
    int pivot = arr[high].id;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].id <= pivot) {
            i++;
            swapStudent(&arr[i], &arr[j]);
        }
    }
    swapStudent(&arr[i + 1], &arr[high]);
    return i + 1;
}

/* Recursive QuickSort implementation */
void quickSortStudents(Student arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortStudents(arr, low, pi - 1);
        quickSortStudents(arr, pi + 1, high);
    }
}

/* Sorts the student array in ascending order of Student ID */
void sortStudents(Student arr[], int n) {
    if (n > 1) {
        quickSortStudents(arr, 0, n - 1);
    }
}

/* Verifies if the array is sorted in ascending order of Student ID */
int isArraySorted(const Student arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i].id > arr[i + 1].id) {
            return 0;
        }
    }
    return 1;
}
