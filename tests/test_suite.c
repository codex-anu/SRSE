#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "student.h"
#include "bst.h"
#include "searching.h"
#include "file_handler.h"
#include "performance.h"

#define TEST_FILE "test_students.dat"

static Student createSampleStudent(int id, const char *name, int age, const char *course, int sem, float mark) {
    Student s;
    s.id = id;
    strncpy(s.name, name, sizeof(s.name) - 1);
    s.name[sizeof(s.name) - 1] = '\0';
    s.age = age;
    strncpy(s.course, course, sizeof(s.course) - 1);
    s.course[sizeof(s.course) - 1] = '\0';
    s.semester = sem;
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        s.marks[i] = mark;
    }
    calculateGradeAndPercentage(&s);
    return s;
}

void testGradeCalculation(void) {
    printf("[TEST] Running testGradeCalculation...\n");

    /* Distinct marks across 5 subjects: 85 + 90 + 78 + 88 + 92 = 433 -> 86.6% -> A */
    Student s;
    s.id = 101;
    strcpy(s.name, "Rahul Sharma");
    s.age = 20;
    strcpy(s.course, "CSE");
    s.semester = 3;
    s.marks[0] = 85.0f;
    s.marks[1] = 90.0f;
    s.marks[2] = 78.0f;
    s.marks[3] = 88.0f;
    s.marks[4] = 92.0f;
    calculateGradeAndPercentage(&s);
    assert(s.totalMarks == 433.0f);
    assert(s.percentage > 86.59f && s.percentage < 86.61f);
    assert(strcmp(s.grade, "A") == 0);

    assert(strcmp(createSampleStudent(102, "T1", 20, "CSE", 1, 95.0f).grade, "A+") == 0);
    assert(strcmp(createSampleStudent(103, "T2", 20, "CSE", 1, 75.0f).grade, "B") == 0);
    assert(strcmp(createSampleStudent(104, "T3", 20, "CSE", 1, 65.0f).grade, "C") == 0);
    assert(strcmp(createSampleStudent(105, "T4", 20, "CSE", 1, 55.0f).grade, "D") == 0);
    assert(strcmp(createSampleStudent(106, "T5", 20, "CSE", 1, 49.0f).grade, "F") == 0);
    printf("  [PASS] 5-subject total, percentage, and grade scale verified.\n");
}

void testBSTOperations(void) {
    printf("[TEST] Running testBSTOperations...\n");
    BSTNode *root = NULL;
    int success = 0;

    /* 1. Empty BST search */
    int comp = 0;
    assert(searchBST(root, 101, &comp) == NULL);

    /* 2. Insert single record */
    Student s1 = createSampleStudent(50, "Fifty", 20, "CSE", 3, 85.0f);
    root = insertBST(root, &s1, &success);
    assert(success == 1);
    assert(root != NULL && root->data.id == 50);

    /* 3. Prevent duplicate insertion */
    Student s1_dup = createSampleStudent(50, "Fifty Dup", 21, "CSE", 3, 80.0f);
    root = insertBST(root, &s1_dup, &success);
    assert(success == 0); /* Rejected duplicate */

    /* 4. Insert multiple nodes to test tree structures (left, right, skewed) */
    Student s2 = createSampleStudent(30, "Thirty", 20, "ECE", 3, 75.0f);
    Student s3 = createSampleStudent(70, "Seventy", 21, "ME", 3, 88.0f);
    Student s4 = createSampleStudent(20, "Twenty", 19, "IT", 1, 90.0f);
    Student s5 = createSampleStudent(40, "Forty", 22, "Civil", 5, 65.0f);
    Student s6 = createSampleStudent(60, "Sixty", 20, "EE", 4, 78.0f);
    Student s7 = createSampleStudent(80, "Eighty", 21, "CSE", 4, 95.0f);

    root = insertBST(root, &s2, &success); assert(success == 1);
    root = insertBST(root, &s3, &success); assert(success == 1);
    root = insertBST(root, &s4, &success); assert(success == 1);
    root = insertBST(root, &s5, &success); assert(success == 1);
    root = insertBST(root, &s6, &success); assert(success == 1);
    root = insertBST(root, &s7, &success); assert(success == 1);

    assert(getTreeNodeCount(root) == 7);
    assert(getTreeHeight(root) == 3);

    /* 5. Search existing and nonexistent */
    comp = 0;
    BSTNode *found = searchBST(root, 60, &comp);
    assert(found != NULL && found->data.id == 60);
    assert(comp > 0);

    comp = 0;
    assert(searchBST(root, 999, &comp) == NULL);

    /* 6. Delete Leaf Node (e.g. 20) */
    int delSuccess = 0;
    root = deleteBST(root, 20, &delSuccess);
    assert(delSuccess == 1);
    assert(searchBST(root, 20, NULL) == NULL);
    assert(getTreeNodeCount(root) == 6);

    /* 7. Delete Node with One Child (add node 10 under 30's left) */
    Student s_temp = createSampleStudent(25, "Twenty-Five", 20, "CSE", 2, 70.0f);
    root = insertBST(root, &s_temp, &success);
    assert(success == 1);
    /* Now node 30 has left child 25 and right child 40. Let's delete 25 to test leaf */
    root = deleteBST(root, 25, &delSuccess);
    assert(delSuccess == 1);
    /* Now node 30 has right child 40 and left child NULL. Delete 30 (one child case) */
    root = deleteBST(root, 30, &delSuccess);
    assert(delSuccess == 1);
    assert(searchBST(root, 30, NULL) == NULL);
    assert(searchBST(root, 40, NULL) != NULL);

    /* 8. Delete Node with Two Children (e.g., Root 50 or Node 70 which has 60 and 80) */
    root = deleteBST(root, 70, &delSuccess);
    assert(delSuccess == 1);
    assert(searchBST(root, 70, NULL) == NULL);
    assert(searchBST(root, 60, NULL) != NULL);
    assert(searchBST(root, 80, NULL) != NULL);

    /* Delete Root node */
    root = deleteBST(root, 50, &delSuccess);
    assert(delSuccess == 1);
    assert(searchBST(root, 50, NULL) == NULL);

    freeBST(root);
    printf("  [PASS] BST Insert, Search, Traversal, and Delete (all 3 cases) verified.\n");
}

void testSearchingAndSorting(void) {
    printf("[TEST] Running testSearchingAndSorting...\n");
    Student arr[5];
    arr[0] = createSampleStudent(404, "Dave", 21, "CSE", 4, 88.0f);
    arr[1] = createSampleStudent(101, "Alice", 20, "ECE", 3, 91.0f);
    arr[2] = createSampleStudent(303, "Charlie", 22, "ME", 5, 76.0f);
    arr[3] = createSampleStudent(202, "Bob", 19, "IT", 2, 85.0f);
    arr[4] = createSampleStudent(505, "Eve", 20, "Civil", 3, 95.0f);

    /* Test Linear Search on unsorted array */
    int comp = 0;
    int idx = linearSearch(arr, 5, 303, &comp);
    assert(idx == 2);
    assert(comp == 3);

    idx = linearSearch(arr, 5, 999, &comp);
    assert(idx == -1);
    assert(comp == 5);

    /* Test QuickSort */
    assert(!isArraySorted(arr, 5));
    sortStudents(arr, 5);
    assert(isArraySorted(arr, 5));
    assert(arr[0].id == 101);
    assert(arr[1].id == 202);
    assert(arr[2].id == 303);
    assert(arr[3].id == 404);
    assert(arr[4].id == 505);

    /* Test Binary Search on sorted array */
    comp = 0;
    idx = binarySearch(arr, 5, 404, &comp);
    assert(idx == 3);
    assert(comp <= 3); /* log2(5) is at most 3 comparisons */

    comp = 0;
    idx = binarySearch(arr, 5, 999, &comp);
    assert(idx == -1);

    printf("  [PASS] Linear Search, Binary Search, and QuickSort verified.\n");
}

void testFilePersistence(void) {
    printf("[TEST] Running testFilePersistence...\n");
    Student arr[3];
    arr[0] = createSampleStudent(10, "Record 1", 20, "CSE", 1, 80.0f);
    arr[1] = createSampleStudent(20, "Record 2", 21, "ECE", 2, 85.0f);
    arr[2] = createSampleStudent(30, "Record 3", 22, "ME", 3, 90.0f);

    /* Save to test file */
    int saveOk = saveRecordsToFile(TEST_FILE, arr, 3);
    assert(saveOk == 1);

    /* Load back into clean array and BST */
    Student loadedArr[MAX_STUDENTS];
    int loadedCount = 0;
    BSTNode *loadedBST = NULL;

    int loadOk = loadRecordsFromFile(TEST_FILE, loadedArr, &loadedCount, &loadedBST);
    assert(loadOk == 1);
    assert(loadedCount == 3);
    assert(loadedArr[0].id == 10);
    assert(loadedArr[1].id == 20);
    assert(loadedArr[2].id == 30);
    assert(getTreeNodeCount(loadedBST) == 3);

    int comp = 0;
    assert(searchBST(loadedBST, 20, &comp) != NULL);
    assert(loadedArr[1].marks[0] == 85.0f && loadedArr[1].marks[4] == 85.0f);
    assert(loadedArr[1].totalMarks == 425.0f);

    freeBST(loadedBST);
    loadedBST = NULL;
    remove(TEST_FILE);

    /* Test legacy format detection & safe backup */
    FILE *legacyFp = fopen(TEST_FILE, "wb");
    assert(legacyFp != NULL);
    int legacyCount = 2;
    fwrite(&legacyCount, sizeof(int), 1, legacyFp);
    fclose(legacyFp);

    loadedCount = 99;
    loadOk = loadRecordsFromFile(TEST_FILE, loadedArr, &loadedCount, &loadedBST);
    assert(loadOk == 1);
    assert(loadedCount == 0);
    assert(loadedBST == NULL);

    /* Verify backup file was created and clean up */
    FILE *bakCheck = fopen("test_students.dat.bak", "rb");
    assert(bakCheck != NULL);
    fclose(bakCheck);
    remove("test_students.dat.bak");
    remove(TEST_FILE);
    printf("  [PASS] File persistence (5-subject save/reload & legacy backup) verified.\n");
}

int main(void) {
    printf("========================================\n");
    printf("   STARTING AUTOMATED DSA TEST SUITE    \n");
    printf("========================================\n");

    testGradeCalculation();
    testBSTOperations();
    testSearchingAndSorting();
    testFilePersistence();

    printf("\n[SUCCESS] ALL INTERNAL DSA AND PERSISTENCE TESTS PASSED CLEANLY!\n");
    return 0;
}
