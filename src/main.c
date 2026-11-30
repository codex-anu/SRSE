#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"
#include "bst.h"
#include "searching.h"
#include "file_handler.h"
#include "performance.h"

/* Global in-memory state */
static Student students[MAX_STUDENTS];
static int studentCount = 0;
static BSTNode *bstRoot = NULL;

/* Helper to synchronize BST from current student array */
static void rebuildBSTFromArray(void) {
    if (bstRoot != NULL) {
        freeBST(bstRoot);
        bstRoot = NULL;
    }
    for (int i = 0; i < studentCount; i++) {
        int success = 0;
        bstRoot = insertBST(bstRoot, &students[i], &success);
    }
}

/* Operation 1: Add a new student record */
static void handleAddStudent(void) {
    printf("\n----------------------------------------\n");
    printf("         ADD NEW STUDENT RECORD         \n");
    printf("----------------------------------------\n");

    if (studentCount >= MAX_STUDENTS) {
        printf("[!] Database is full (maximum capacity %d reached).\n", MAX_STUDENTS);
        return;
    }

    int id = getValidInt("Enter Student ID (1 - 99999): ", 1, 99999);

    /* Check for duplicate ID using BST Search for O(log n) efficiency */
    int dummyComp = 0;
    if (searchBST(bstRoot, id, &dummyComp) != NULL) {
        printf("\n[!] Error: Student with ID %d already exists!\n", id);
        printf("[!] Duplicate Student IDs are strictly prohibited.\n");
        return;
    }

    Student newStudent;
    newStudent.id = id;

    getValidString("Enter Full Name: ", newStudent.name, MAX_NAME_LEN);
    newStudent.age = getValidInt("Enter Age (15 - 100): ", 15, 100);
    getValidString("Enter Course / Branch (e.g., Computer Science): ", newStudent.course, MAX_COURSE_LEN);
    newStudent.semester = getValidInt("Enter Current Semester (1 - 8): ", 1, 8);

    /* Prompt for 6 subject marks and automatically compute total, percentage & grade */
    inputAllSubjectMarks(&newStudent);

    /* Insert into BST */
    int bstSuccess = 0;
    bstRoot = insertBST(bstRoot, &newStudent, &bstSuccess);
    if (!bstSuccess) {
        printf("[!] Error: Failed to insert record into Binary Search Tree.\n");
        return;
    }

    /* Append to array */
    students[studentCount++] = newStudent;

    /* Maintain array sorted by ID for Binary Search */
    sortStudents(students, studentCount);

    /* Persist to permanent storage */
    if (saveRecordsToFile(DEFAULT_DATA_FILE, students, studentCount)) {
        printf("\n[✓] Student record successfully added and saved to file '%s'.\n", DEFAULT_DATA_FILE);
    } else {
        printf("\n[!] Record added to memory, but file auto-save failed.\n");
    }

    printStudentCard(&newStudent);
}

/* Operation 2: Display all student records */
static void handleDisplayStudents(void) {
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                         ALL STUDENT RECORDS                                           \n");
    printf("-------------------------------------------------------------------------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] No student records found. The database is currently empty.\n");
        return;
    }

    printTableHeader();
    for (int i = 0; i < studentCount; i++) {
        printStudentRow(&students[i]);
    }
    printTableFooter();
    printf(">> Total Records Listed: %d\n\n", studentCount);
}

/* Operation 3: Search using BST */
static void handleSearchBST(void) {
    printf("\n----------------------------------------\n");
    printf("         SEARCH STUDENT USING BST       \n");
    printf("----------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] Database is empty. Please add records first.\n");
        return;
    }

    int targetId = getValidInt("Enter Student ID to search: ", 1, 99999);
    int comparisons = 0;

    BSTNode *resultNode = searchBST(bstRoot, targetId, &comparisons);

    if (resultNode != NULL) {
        printf("\n[✓] Student Record Found in BST!");
        printStudentCard(&(resultNode->data));
        printf(">> BST Comparisons Made: %d (Tree Height: %d)\n", comparisons, getTreeHeight(bstRoot));
    } else {
        printf("\n[X] Student with ID %d was NOT FOUND in the BST.\n", targetId);
        printf(">> BST Comparisons Made: %d\n", comparisons);
    }
}

/* Operation 4: Search using Binary Search */
static void handleSearchBinary(void) {
    printf("\n----------------------------------------\n");
    printf("      SEARCH STUDENT VIA BINARY SEARCH  \n");
    printf("----------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] Database is empty. Please add records first.\n");
        return;
    }

    /* Ensure array is sorted */
    sortStudents(students, studentCount);

    int targetId = getValidInt("Enter Student ID to search: ", 1, 99999);
    int comparisons = 0;

    int idx = binarySearch(students, studentCount, targetId, &comparisons);

    if (idx != -1) {
        printf("\n[✓] Student Record Found via Binary Search at sorted index [%d]!", idx);
        printStudentCard(&students[idx]);
        printf(">> Binary Search Comparisons Made: %d (log2(%d) ~= %d)\n",
               comparisons, studentCount, (int)(studentCount > 0 ? (sizeof(int)*8 - __builtin_clz(studentCount)) : 0));
    } else {
        printf("\n[X] Student with ID %d was NOT FOUND using Binary Search.\n", targetId);
        printf(">> Binary Search Comparisons Made: %d\n", comparisons);
    }
}

/* Operation 5: Search using Linear Search */
static void handleSearchLinear(void) {
    printf("\n----------------------------------------\n");
    printf("      SEARCH STUDENT VIA LINEAR SEARCH  \n");
    printf("----------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] Database is empty. Please add records first.\n");
        return;
    }

    int targetId = getValidInt("Enter Student ID to search: ", 1, 99999);
    int comparisons = 0;

    int idx = linearSearch(students, studentCount, targetId, &comparisons);

    if (idx != -1) {
        printf("\n[✓] Student Record Found via Linear Search at position [%d]!", idx + 1);
        printStudentCard(&students[idx]);
        printf(">> Linear Search Comparisons Made: %d (Scanned %d of %d elements)\n",
               comparisons, idx + 1, studentCount);
    } else {
        printf("\n[X] Student with ID %d was NOT FOUND using Linear Search.\n", targetId);
        printf(">> Linear Search Comparisons Made: %d (Full array of %d elements scanned)\n",
               comparisons, studentCount);
    }
}

/* Operation 6: Update an existing student record */
static void handleUpdateStudent(void) {
    printf("\n----------------------------------------\n");
    printf("         UPDATE STUDENT RECORD          \n");
    printf("----------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] Database is empty. No records to update.\n");
        return;
    }

    int targetId = getValidInt("Enter Student ID to update: ", 1, 99999);
    int comparisons = 0;
    int idx = binarySearch(students, studentCount, targetId, &comparisons);

    if (idx == -1) {
        printf("\n[!] Student with ID %d not found. Update aborted.\n", targetId);
        return;
    }

    printf("\n>> Current Student Details:");
    printStudentCard(&students[idx]);

    printf("Choose fields to update:\n");
    printf("1. Update Full Name\n");
    printf("2. Update Age\n");
    printf("3. Update Course / Branch\n");
    printf("4. Update Semester\n");
    printf("5. Update Individual Subject Marks (Subjects 1 - 5)\n");
    printf("6. Update All 5 Subject Marks\n");
    printf("7. Update All Fields (except ID)\n");
    printf("8. Cancel\n");

    int choice = getValidInt("Select an option (1 - 8): ", 1, 8);
    if (choice == 8) {
        printf("[*] Update cancelled by user.\n");
        return;
    }

    if (choice == 1 || choice == 7) {
        getValidString("Enter New Full Name: ", students[idx].name, MAX_NAME_LEN);
    }
    if (choice == 2 || choice == 7) {
        students[idx].age = getValidInt("Enter New Age (15 - 100): ", 15, 100);
    }
    if (choice == 3 || choice == 7) {
        getValidString("Enter New Course / Branch: ", students[idx].course, MAX_COURSE_LEN);
    }
    if (choice == 4 || choice == 7) {
        students[idx].semester = getValidInt("Enter New Semester (1 - 8): ", 1, 8);
    }
    if (choice == 5) {
        int subNum = getValidInt("Enter Subject Number to update (1 - 5): ", 1, NUM_SUBJECTS);
        char prompt[48];
        snprintf(prompt, sizeof(prompt), "Enter New Marks for Subject %d (0.0 - %.1f): ",
                 subNum, MAX_MARKS_PER_SUBJECT);
        students[idx].marks[subNum - 1] = getValidFloat(prompt, 0.0f, MAX_MARKS_PER_SUBJECT);
        calculateGradeAndPercentage(&students[idx]);
    }
    if (choice == 6 || choice == 7) {
        inputAllSubjectMarks(&students[idx]);
    }

    /* Rebuild BST so that tree data is perfectly synchronized */
    rebuildBSTFromArray();

    /* Save to file */
    saveRecordsToFile(DEFAULT_DATA_FILE, students, studentCount);

    printf("\n[✓] Student record updated successfully and persisted to disk!\n");
    printStudentCard(&students[idx]);
}

/* Operation 7: Delete a student record */
static void handleDeleteStudent(void) {
    printf("\n----------------------------------------\n");
    printf("         DELETE STUDENT RECORD          \n");
    printf("----------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] Database is empty. No records to delete.\n");
        return;
    }

    int targetId = getValidInt("Enter Student ID to delete: ", 1, 99999);
    int comparisons = 0;
    int idx = binarySearch(students, studentCount, targetId, &comparisons);

    if (idx == -1) {
        printf("\n[!] Student with ID %d not found. Deletion aborted.\n", targetId);
        return;
    }

    printf("\n>> Record to be deleted:");
    printStudentCard(&students[idx]);

    char confirm;
    printf("Are you sure you want to permanently delete this student? (y/n): ");
    if (scanf(" %c", &confirm) != 1) {
        clearInputBuffer();
        printf("[*] Invalid confirmation input. Deletion cancelled.\n");
        return;
    }
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("[*] Deletion cancelled by user.\n");
        return;
    }

    /* Delete from BST */
    int bstDeleted = 0;
    bstRoot = deleteBST(bstRoot, targetId, &bstDeleted);

    /* Delete from Array by shifting */
    for (int i = idx; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;

    /* Save updated records to file */
    saveRecordsToFile(DEFAULT_DATA_FILE, students, studentCount);

    printf("\n[✓] Student ID %d deleted successfully from BST, in-memory array, and file!\n", targetId);
}

/* Operation 8: Display BST Traversals & Visualization */
static void handleBSTTraversals(void) {
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                     BINARY SEARCH TREE TRAVERSALS                                     \n");
    printf("-------------------------------------------------------------------------------------------------------\n");

    if (bstRoot == NULL) {
        printf("[!] BST is currently empty. Please add student records first.\n");
        return;
    }

    printf("\n--- 1. INORDER TRAVERSAL (Sorted order: Left -> Root -> Right) ---\n");
    printTableHeader();
    inorderTraversal(bstRoot);
    printTableFooter();

    printf("\n--- 2. PREORDER TRAVERSAL (Hierarchical order: Root -> Left -> Right) ---\n");
    preorderTraversal(bstRoot);

    printf("\n--- 3. POSTORDER TRAVERSAL (Bottom-up order: Left -> Right -> Root) ---\n");
    postorderTraversal(bstRoot);

    printf("\n--- 4. BST STRUCTURAL DIAGRAM (Console 2D View) ---");
    displayTreeStructure(bstRoot, 0);

    printf("\n\n--- 5. TREE METRICS ---\n");
    printf("  Total Nodes : %d\n", getTreeNodeCount(bstRoot));
    printf("  Tree Height : %d\n", getTreeHeight(bstRoot));
    printf("  Root ID     : %d\n", bstRoot->data.id);
    printf("-------------------------------------------------------------------------------------------------------\n\n");
}

/* Operation 9: Compare Searching Algorithms */
static void handleCompareAlgorithms(void) {
    printf("\n------------------------------------------------------------------------\n");
    printf("              SEARCH ALGORITHM BENCHMARK & COMPARISON                   \n");
    printf("------------------------------------------------------------------------\n");

    if (studentCount == 0) {
        printf("[!] Database is empty. Please add student records first.\n");
        return;
    }

    int targetId = getValidInt("Enter Student ID to benchmark across algorithms: ", 1, 99999);
    runSearchComparison(students, studentCount, bstRoot, targetId);
}

/* Preloads 5 Indian demo student records when the database is empty */
static void loadDemoStudents(void) {
    const struct {
        int id;
        const char *name;
        int age;
        const char *branch;
        int semester;
        float marks[NUM_SUBJECTS];
    } demoData[5] = {
        {101, "Rahul Sharma", 20, "CSE", 3, {85.0f, 90.0f, 78.0f, 88.0f, 92.0f}},
        {102, "Priya Verma",  19, "CSE", 3, {92.0f, 95.0f, 89.0f, 94.0f, 90.0f}},
        {103, "Arjun Singh",  20, "IT",  3, {75.0f, 82.0f, 80.0f, 78.0f, 85.0f}},
        {104, "Sneha Gupta",  19, "ECE", 3, {65.0f, 72.0f, 68.0f, 75.0f, 70.0f}},
        {105, "Aman Yadav",   21, "CSE", 3, {55.0f, 60.0f, 58.0f, 62.0f, 65.0f}}
    };

    for (int i = 0; i < 5; i++) {
        Student s;
        s.id = demoData[i].id;
        strncpy(s.name, demoData[i].name, MAX_NAME_LEN - 1);
        s.name[MAX_NAME_LEN - 1] = '\0';
        s.age = demoData[i].age;
        strncpy(s.course, demoData[i].branch, MAX_COURSE_LEN - 1);
        s.course[MAX_COURSE_LEN - 1] = '\0';
        s.semester = demoData[i].semester;
        for (int j = 0; j < NUM_SUBJECTS; j++) {
            s.marks[j] = demoData[i].marks[j];
        }
        calculateGradeAndPercentage(&s);

        int bstSuccess = 0;
        bstRoot = insertBST(bstRoot, &s, &bstSuccess);
        if (bstSuccess && studentCount < MAX_STUDENTS) {
            students[studentCount++] = s;
        }
    }

    sortStudents(students, studentCount);
    saveRecordsToFile(DEFAULT_DATA_FILE, students, studentCount);
    printf("[✓] Preloaded %d demo student records into BST, array, and '%s'.\n",
           studentCount, DEFAULT_DATA_FILE);
}

/* Main menu banner */
static void displayMainMenu(void) {
    printf("\n");
    printf("=============================================\n");
    printf("        STUDENT RECORD SEARCH ENGINE\n");
    printf("=============================================\n");
    printf("Total Students: %d\n", studentCount);
    printf("---------------------------------------------\n");
    printf(" 1. Add Student Record\n");
    printf(" 2. Display All Students\n");
    printf(" 3. Search Student Using BST\n");
    printf(" 4. Search Student Using Binary Search\n");
    printf(" 5. Search Student Using Linear Search\n");
    printf(" 6. Update Student Record\n");
    printf(" 7. Delete Student Record\n");
    printf(" 8. Display BST Traversals\n");
    printf(" 9. Compare Searching Algorithms\n");
    printf(" 10. Exit\n");
    printf("=============================================\n");
}

int main(void) {
    printf("\n[+] Initializing Student Record Search Engine...\n");

    /* Load persistent records from disk */
    if (loadRecordsFromFile(DEFAULT_DATA_FILE, students, &studentCount, &bstRoot)) {
        if (studentCount > 0) {
            sortStudents(students, studentCount);
            printf("[✓] Loaded %d student record(s) from '%s'. BST successfully reconstructed.\n",
                   studentCount, DEFAULT_DATA_FILE);
        } else {
            printf("[*] Database is empty. Loading initial demo student records...\n");
            loadDemoStudents();
        }
    } else {
        printf("[!] Notice: No valid existing database found. Loading initial demo student records...\n");
        loadDemoStudents();
    }

    int running = 1;
    while (running) {
        displayMainMenu();
        int choice = getValidInt("Enter your choice (1 - 10): ", 1, 10);

        switch (choice) {
            case 1:
                handleAddStudent();
                break;
            case 2:
                handleDisplayStudents();
                break;
            case 3:
                handleSearchBST();
                break;
            case 4:
                handleSearchBinary();
                break;
            case 5:
                handleSearchLinear();
                break;
            case 6:
                handleUpdateStudent();
                break;
            case 7:
                handleDeleteStudent();
                break;
            case 8:
                handleBSTTraversals();
                break;
            case 9:
                handleCompareAlgorithms();
                break;
            case 10:
                printf("\n[*] Saving final state and releasing resources...\n");
                saveRecordsToFile(DEFAULT_DATA_FILE, students, studentCount);
                freeBST(bstRoot);
                bstRoot = NULL;
                printf("[✓] All memory freed. Data safely saved.\n");
                printf("[+] Thank you for using Student Record Search Engine. Goodbye!\n\n");
                running = 0;
                break;
            default:
                printf("[!] Unknown option. Please select 1 - 10.\n");
                break;
        }
    }

    return 0;
}
