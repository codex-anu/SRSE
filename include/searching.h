#ifndef SEARCHING_H
#define SEARCHING_H

#include "student.h"

/* Linear Search across student array */
int linearSearch(const Student arr[], int n, int targetId, int *comparisons);

/* Binary Search across sorted student array */
int binarySearch(const Student arr[], int n, int targetId, int *comparisons);

/* Sorting algorithms to prepare array for Binary Search */
void sortStudents(Student arr[], int n);
void quickSortStudents(Student arr[], int low, int high);
int isArraySorted(const Student arr[], int n);

#endif /* SEARCHING_H */
