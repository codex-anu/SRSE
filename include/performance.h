#ifndef PERFORMANCE_H
#define PERFORMANCE_H

#include "student.h"
#include "bst.h"

/* Structure to store benchmark metrics for an algorithm */
typedef struct {
    const char *algorithmName;
    int comparisons;
    double executionTimeMicroseconds;
    int isFound;
    Student foundStudent;
    const char *bestCase;
    const char *avgCase;
    const char *worstCase;
} SearchBenchmarkResult;

/* Runs benchmark comparing Linear Search, Binary Search, and BST Search */
void runSearchComparison(Student arr[], int n, BSTNode *bstRoot, int targetId);

/* Prints the theoretical complexity comparison table */
void printTheoreticalComplexityTable(void);

#endif /* PERFORMANCE_H */
