#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "performance.h"
#include "searching.h"

#define BENCHMARK_ITERATIONS 50000

/* Helper to get high-resolution timestamp */
static double getElapsedTimeMicroseconds(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000000.0 / (double)freq.QuadPart;
}

/* Prints the theoretical complexity reference table */
void printTheoreticalComplexityTable(void) {
    printf("\n========================================================================\n");
    printf("                    THEORETICAL COMPLEXITY REFERENCE                    \n");
    printf("========================================================================\n");
    printf("+-----------------------+------------+------------------+--------------+\n");
    printf("| Algorithm             | Best Case  | Average Case     | Worst Case   |\n");
    printf("+-----------------------+------------+------------------+--------------+\n");
    printf("| Linear Search         | O(1)       | O(n)             | O(n)         |\n");
    printf("| Binary Search         | O(1)       | O(log n)         | O(log n)     |\n");
    printf("| BST Search            | O(1)       | O(log n)*        | O(n)         |\n");
    printf("+-----------------------+------------+------------------+--------------+\n");
    printf(" *Note: BST average-case O(log n) assumes reasonably balanced insertion.\n");
    printf("  In the worst-case (skewed tree), BST height degrades to n, yielding O(n).\n");
    printf("========================================================================\n\n");
}

/* Executes comparative search benchmark across all three algorithms */
void runSearchComparison(Student arr[], int n, BSTNode *bstRoot, int targetId) {
    if (n <= 0) {
        printf("\n[!] No records available to perform comparison. Please add records first.\n");
        return;
    }

    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);

    /* 1. Linear Search Measurement */
    SearchBenchmarkResult linearRes;
    linearRes.algorithmName = "Linear Search";
    linearRes.bestCase = "O(1)";
    linearRes.avgCase = "O(n)";
    linearRes.worstCase = "O(n)";

    int linearComp = 0;
    int linearIdx = linearSearch(arr, n, targetId, &linearComp);
    linearRes.comparisons = linearComp;
    linearRes.isFound = (linearIdx != -1);
    if (linearRes.isFound) {
        linearRes.foundStudent = arr[linearIdx];
    }

    QueryPerformanceCounter(&start);
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        int dummyComp = 0;
        linearSearch(arr, n, targetId, &dummyComp);
    }
    QueryPerformanceCounter(&end);
    linearRes.executionTimeMicroseconds = getElapsedTimeMicroseconds(start, end, freq) / BENCHMARK_ITERATIONS;

    /* 2. Binary Search Measurement */
    /* Ensure array is sorted for Binary Search */
    sortStudents(arr, n);

    SearchBenchmarkResult binaryRes;
    binaryRes.algorithmName = "Binary Search";
    binaryRes.bestCase = "O(1)";
    binaryRes.avgCase = "O(log n)";
    binaryRes.worstCase = "O(log n)";

    int binaryComp = 0;
    int binaryIdx = binarySearch(arr, n, targetId, &binaryComp);
    binaryRes.comparisons = binaryComp;
    binaryRes.isFound = (binaryIdx != -1);
    if (binaryRes.isFound) {
        binaryRes.foundStudent = arr[binaryIdx];
    }

    QueryPerformanceCounter(&start);
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        int dummyComp = 0;
        binarySearch(arr, n, targetId, &dummyComp);
    }
    QueryPerformanceCounter(&end);
    binaryRes.executionTimeMicroseconds = getElapsedTimeMicroseconds(start, end, freq) / BENCHMARK_ITERATIONS;

    /* 3. BST Search Measurement */
    SearchBenchmarkResult bstRes;
    bstRes.algorithmName = "BST Search";
    bstRes.bestCase = "O(1)";
    bstRes.avgCase = "O(log n)*";
    bstRes.worstCase = "O(n)";

    int bstComp = 0;
    BSTNode *bstNode = searchBST(bstRoot, targetId, &bstComp);
    bstRes.comparisons = bstComp;
    bstRes.isFound = (bstNode != NULL);
    if (bstRes.isFound) {
        bstRes.foundStudent = bstNode->data;
    }

    QueryPerformanceCounter(&start);
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        int dummyComp = 0;
        searchBST(bstRoot, targetId, &dummyComp);
    }
    QueryPerformanceCounter(&end);
    bstRes.executionTimeMicroseconds = getElapsedTimeMicroseconds(start, end, freq) / BENCHMARK_ITERATIONS;

    /* Display Benchmark Comparison Results */
    printf("\n========================================================================================\n");
    printf("                  SEARCH ALGORITHM PERFORMANCE BENCHMARK RESULTS                        \n");
    printf("========================================================================================\n");
    printf(" Target Student ID  : %d\n", targetId);
    printf(" Total Records (n)  : %d\n", n);
    printf(" Current Tree Height: %d\n", getTreeHeight(bstRoot));
    printf(" Search Status      : %s\n", linearRes.isFound ? "FOUND" : "NOT FOUND");
    printf("+-----------------------+-------------+-------------+--------------+-----------+-----------+\n");
    printf("| Algorithm             | Comparisons | Time (us)   | Status       | Best Case | Avg Case  |\n");
    printf("+-----------------------+-------------+-------------+--------------+-----------+-----------+\n");
    printf("| %-21s | %-11d | %-11.4f | %-12s | %-9s | %-9s |\n",
           linearRes.algorithmName, linearRes.comparisons, linearRes.executionTimeMicroseconds,
           linearRes.isFound ? "SUCCESS" : "NOT FOUND", linearRes.bestCase, linearRes.avgCase);
    printf("| %-21s | %-11d | %-11.4f | %-12s | %-9s | %-9s |\n",
           binaryRes.algorithmName, binaryRes.comparisons, binaryRes.executionTimeMicroseconds,
           binaryRes.isFound ? "SUCCESS" : "NOT FOUND", binaryRes.bestCase, binaryRes.avgCase);
    printf("| %-21s | %-11d | %-11.4f | %-12s | %-9s | %-9s |\n",
           bstRes.algorithmName, bstRes.comparisons, bstRes.executionTimeMicroseconds,
           bstRes.isFound ? "SUCCESS" : "NOT FOUND", bstRes.bestCase, bstRes.avgCase);
    printf("+-----------------------+-------------+-------------+--------------+-----------+-----------+\n");

    /* Show details of student if found */
    if (linearRes.isFound) {
        printf("\n>> Record Details Found:");
        printStudentCard(&linearRes.foundStudent);
    } else {
        printf("\n[!] Student with ID %d does not exist in the database.\n", targetId);
    }

    /* Print Theoretical Complexity Table */
    printTheoreticalComplexityTable();
}
