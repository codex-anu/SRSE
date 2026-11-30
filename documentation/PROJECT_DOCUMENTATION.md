# ACADEMIC PROJECT DOCUMENTATION

---

## 1. COVER PAGE / PROJECT TITLE

**Project Title:** Student Record Search Engine (SRSE)  
**Subtitle:** A Modular C11 CLI Application Demonstrating Binary Search Trees, Binary Search, Linear Search, and Persistent Binary File Storage  
**Course / Discipline:** Bachelor of Technology (B.Tech) — Computer Science & Engineering (CSE)  
**Subject:** Data Structures and Algorithms (DSA)  
**Programming Language:** C (ISO C11)  

---

## 2. ABSTRACT

The **Student Record Search Engine (SRSE)** is a menu-driven command-line application developed in standard **C (C11)** without external libraries or databases. Designed as an academic Data Structures and Algorithms (DSA) project, SRSE manages student academic records—each storing a unique Student ID, personal and branch metadata, and marks across **five subjects** (out of 100 each, maximum total 500)—while automatically computing total marks, percentage, and letter grades.

To demonstrate algorithmic trade-offs in practice, the system maintains synchronized in-memory representations using a dynamically allocated **Binary Search Tree (BST)** and a **sorted contiguous array** (sorted via QuickSort), backed by versioned binary file persistence (`students.dat`). Users can perform full CRUD operations, inspect Inorder/Preorder/Postorder traversals alongside a 2D console tree view, and run real-time empirical search benchmarks comparing **Linear Search**, **Binary Search**, and **BST Search** in terms of comparison counts and microsecond execution latency.

---

## 3. INTRODUCTION

Efficient record retrieval is a foundational requirement in educational institutions and enterprise data systems. While simple linear scanning suffices for tiny datasets, retrieval latency grows linearly ($O(n)$) as records accumulate. Binary Search reduces lookup complexity to logarithmic time ($O(\log n)$) over contiguous arrays, yet maintaining sorted order during frequent insertions and deletions requires $O(n)$ element shifting. Conversely, a Binary Search Tree (BST) leverages dynamic heap allocation and pointer linking to achieve $O(\log n)$ average-case search, insertion, and deletion without contiguous memory relocation.

The Student Record Search Engine bridges classroom DSA theory with systems-level C programming by implementing all three searching techniques genuinely in modular C source files, synchronizing them with disk storage, and quantifying their runtime behavior side by side.

---

## 4. PROBLEM STATEMENT

Conventional beginner-level student record programs frequently exhibit several engineering and pedagogical shortcomings:
1. Reliance solely on sequential ($O(n)$) search without demonstrating logarithmic alternatives.
2. Unsynchronized data structures or volatile in-memory storage that loses data when the program exits.
3. Fragile file I/O that crashes or corrupts records when encountering older or incompatible data formats.
4. Inadequate input validation (`scanf` buffer bugs) and memory leaks from unfreed `malloc` allocations.
5. Monolithic `main()` implementations lacking modular separation of headers, sources, and automated tests.

SRSE solves these challenges through a modular `include/` + `src/` + `tests/` architecture, strict input validation, versioned binary persistence with automatic legacy backup, full BST memory cleanup, and empirical benchmarking.

---

## 5. OBJECTIVES

1. Implement a dynamic **Binary Search Tree (BST)** in C keyed by unique Student ID, supporting insertion, search, three-case deletion, traversals, and visual display.
2. Implement **QuickSort** and iterative **Binary Search** on an array of `Student` structures.
3. Implement **Linear Search** as an $O(n)$ baseline for empirical performance comparison.
4. Support a **5-subject marks system** (`0`–`100` per subject, maximum `500`) with automated calculation of Total, Percentage, and Grade.
5. Preload **5 realistic Indian demo student records** when the database is empty without duplicating records across restarts.
6. Persist all student records reliably in `students.dat` with safe legacy format detection and backup (`students.dat.bak`).
7. Compile cleanly under GCC using `-Wall -Wextra -std=c11` with zero warnings and zero memory leaks.

---

## 6. SCOPE OF THE PROJECT

- **In Scope:**
  - Single-user CLI student record management (up to `MAX_STUDENTS = 1000`).
  - Five-subject marks storage, validation, and automated grade evaluation.
  - Genuine implementations of BST Search, Binary Search, Linear Search, and QuickSort.
  - Microsecond-level empirical search benchmarking and comparison reporting.
  - Versioned binary persistence and automated unit/integration testing.
- **Out of Scope:**
  - Multi-user concurrent networking or relational SQL databases.
  - Graphical user interfaces (GUI) or external third-party libraries.

---

## 7. HARDWARE REQUIREMENTS

- **Processor:** Intel Core i3 / AMD Ryzen 3 (or any x86/x64 processor)
- **RAM:** Minimum 512 MB (runtime footprint is under 2 MB)
- **Storage:** Minimum 50 MB free disk space
- **Display:** Standard terminal / Windows PowerShell console (recommended width ≥ 110 columns for table output)

---

## 8. SOFTWARE REQUIREMENTS

- **Operating System:** Windows 10 / 11 (PowerShell or Command Prompt)
- **Compiler:** GNU Compiler Collection (GCC / MinGW) with C11 support (`-std=c11`)
- **IDE / Editor:** Visual Studio Code or any C source editor

---

## 9. TECHNOLOGIES USED

| Category | Technology / Standard |
|---|---|
| Programming Language | C (ISO C11) |
| Compiler Flags | `gcc -Wall -Wextra -std=c11 -Iinclude` |
| Standard Libraries | `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<assert.h>` |
| High-Resolution Timing | `<windows.h>` (`QueryPerformanceCounter`, `QueryPerformanceFrequency`) |
| Persistence Format | Versioned Binary File I/O (`fopen`, `fread`, `fwrite`, `rename`) |

---

## 10. DATA STRUCTURES USED

### 10.1 `Student` Structure (`include/student.h`)
Encapsulates all attributes for a single student record:
```c
#define MAX_NAME_LEN 50
#define MAX_COURSE_LEN 50
#define MAX_GRADE_LEN 5
#define MAX_STUDENTS 1000
#define NUM_SUBJECTS 5
#define MAX_MARKS_PER_SUBJECT 100.0f
#define MAX_TOTAL_MARKS (NUM_SUBJECTS * MAX_MARKS_PER_SUBJECT)

typedef struct {
    int id;                         /* Unique Student ID */
    char name[MAX_NAME_LEN];        /* Full Name */
    int age;                        /* Age */
    char course[MAX_COURSE_LEN];    /* Course / Branch */
    int semester;                   /* Current Semester (1-8) */
    float marks[NUM_SUBJECTS];      /* Marks for 5 subjects (0-100 each) */
    float totalMarks;               /* Sum of 5 subjects (out of 500) */
    float percentage;               /* Percentage (0.0 to 100.0) */
    char grade[MAX_GRADE_LEN];      /* Calculated Grade (A+, A, B, C, D, F) */
} Student;
```

### 10.2 `BSTNode` Structure (`include/bst.h`)
Dynamically allocated node forming the Binary Search Tree:
```c
typedef struct BSTNode {
    Student data;                   /* Student record payload */
    struct BSTNode *left;           /* Pointer to left child (ID < parent ID) */
    struct BSTNode *right;          /* Pointer to right child (ID > parent ID) */
} BSTNode;
```

### 10.3 Contiguous Student Array (`src/main.c`)
A static array `Student students[MAX_STUDENTS]` maintained in ascending order of `id` via QuickSort so Binary Search can operate directly in $O(\log n)$ time, while Linear Search scans it sequentially for performance comparison.

---

## 11. BINARY SEARCH TREE EXPLANATION

A **Binary Search Tree (BST)** is a node-based binary tree satisfying the **BST Ordering Property**:
- Every node in the **left subtree** of node $N$ has a Student ID strictly less than $N.\text{data.id}$.
- Every node in the **right subtree** of node $N$ has a Student ID strictly greater than $N.\text{data.id}$.
- Duplicate Student IDs are disallowed, ensuring every node represents a unique student record.

Because each comparison eliminates either the left or right subtree, an average balanced BST resolves lookups in $O(\log n)$ steps. However, if records are inserted in strictly ascending order (such as `101, 102, 103, 104, 105`), the BST becomes right-skewed with height $n$, illustrating the theoretical worst-case $O(n)$ behavior directly in the project's diagnostics.

---

## 12. BST OPERATIONS

1. **Creation (`createBSTNode`)**: Allocates `sizeof(BSTNode)` on the heap with `malloc()`, copies the `Student` struct, and initializes `left = right = NULL`.
2. **Insertion (`insertBST`)**: Recursively descends left or right by comparing `student->id` against `root->data.id`. If an equal ID is encountered, sets `*success = 0` and rejects the duplicate.
3. **Search (`searchBST`)**: Iteratively traverses from `root` to `NULL`, incrementing `*comparisons` at each visited node until a match is found or the search terminates.
4. **Deletion (`deleteBST`)**: Handles all three structural cases:
   - **Case 1 (Leaf Node — 0 Children):** Frees the node and returns `NULL` to the parent.
   - **Case 2 (Single Child — 1 Child):** Frees the node and returns its non-`NULL` child pointer to bypass the deleted node.
   - **Case 3 (Two Children):** Finds the **inorder successor** (`findMinNode(root->right)`), copies its `Student` data into `root->data`, and recursively deletes the successor node from `root->right`.
5. **Traversals:**
   - **Inorder (`Left -> Root -> Right`):** Outputs all student records sorted in ascending order by Student ID.
   - **Preorder (`Root -> Left -> Right`):** Displays node hierarchy top-down (`ID`, `Name`, `Branch`, `Total/500`, `Pct`, `Grade`).
   - **Postorder (`Left -> Right -> Root`):** Processes children before parent; also used by `freeBST()` to deallocate the entire tree without dangling pointers.
6. **2D Tree Visualization (`displayTreeStructure`)**: Uses reverse-inorder traversal with horizontal indentation to render the live BST topology in the terminal.

---

## 13. BINARY SEARCH EXPLANATION

**Binary Search** (`binarySearch` in `src/searching.c`) is a divide-and-conquer algorithm operating on a sorted contiguous array of `Student` records:
1. Initialize `low = 0` and `high = n - 1`.
2. While `low <= high`, compute `mid = low + (high - low) / 2` (preventing integer overflow) and increment `*comparisons`.
3. If `arr[mid].id == targetId`, return `mid`.
4. If `arr[mid].id < targetId`, discard the lower half (`low = mid + 1`).
5. Otherwise, discard the upper half (`high = mid - 1`).
6. Return `-1` if the search window closes without a match.

---

## 14. LINEAR SEARCH EXPLANATION

**Linear Search** (`linearSearch` in `src/searching.c`) sequentially inspects each element from index `0` to `n - 1`:
- At each index `i`, `*comparisons` is incremented and `arr[i].id == targetId` is tested.
- Returns `i` immediately on a match, or `-1` after scanning all `n` records.
- Serves as the empirical baseline against Binary Search and BST Search.

---

## 15. SEARCHING ALGORITHM COMPARISON

The **Compare Searching Algorithms** module (`src/performance.c`) runs all three algorithms against the same Student ID:
1. Runs each algorithm once to record the exact **comparison count** and **search status** (`SUCCESS` / `NOT FOUND`).
2. Runs each algorithm for `50,000` iterations (`BENCHMARK_ITERATIONS`) bracketed by Windows `QueryPerformanceCounter()` calls to compute stable average execution time in **microseconds ($\mu\text{s}$)**.
3. Displays the empirical results table alongside the **Tree Height**, **Total Records ($n$)**, **Student Record Card** (when found), and **Theoretical Complexity Reference Table**.

---

## 16. SYSTEM ARCHITECTURE

```text
+------------------------------------------------------------------------------+
|                       CONSOLE USER INTERFACE (src/main.c)                    |
|     Menu Driver • Demo Preloader • Array/BST Sync • Confirmation Prompts     |
+------------------------------------------------------------------------------+
        |                              |                              |
        v                              v                              v
+---------------+             +-----------------+            +-----------------+
| Student Model |             |  BST Subsystem  |            | Search & Bench  |
| src/student.c |             |    src/bst.c    |            | src/searching.c |
|               |             |                 |            | src/performance |
+---------------+             +-----------------+            +-----------------+
        |                              |                              |
        +------------------------------+------------------------------+
                                       |
                                       v
                     +-----------------------------------+
                     |   Versioned Binary Persistence    |
                     |       src/file_handler.c          |
                     |  [students.dat / students.dat.bak]|
                     +-----------------------------------+
```

---

## 17. MODULE DESCRIPTION

| Module | Files | Responsibility |
|---|---|---|
| **Student** | `include/student.h`, `src/student.c` | `Student` struct (5 subjects), input validation (`getValidInt`, `getValidFloat`, `getValidString`), `inputAllSubjectMarks()`, `calculateGradeAndPercentage()`, table & card formatting. |
| **BST** | `include/bst.h`, `src/bst.c` | Dynamic `BSTNode` allocation, `insertBST()`, `searchBST()`, `deleteBST()`, `inorderTraversal()`, `preorderTraversal()`, `postorderTraversal()`, `displayTreeStructure()`, `getTreeHeight()`, `freeBST()`. |
| **Searching** | `include/searching.h`, `src/searching.c` | `linearSearch()`, `binarySearch()`, `quickSortStudents()`, `sortStudents()`, and `isArraySorted()`. |
| **File Handler** | `include/file_handler.h`, `src/file_handler.c` | `FileHeader` versioning (`FILE_MAGIC`, `FILE_FORMAT_VERSION = 3`), `saveRecordsToFile()`, `loadRecordsFromFile()`, and safe legacy backup (`backupLegacyFile()`). |
| **Performance** | `include/performance.h`, `src/performance.c` | `runSearchComparison()` microsecond benchmarking and `printTheoreticalComplexityTable()`. |
| **Main Controller** | `src/main.c` | Startup loading, `loadDemoStudents()`, interactive menu loop, CRUD handlers, BST/array/file synchronization, and clean memory release on exit. |
| **Test Suite** | `tests/test_suite.c` | Automated unit and persistence tests validating 5-subject grading, BST operations, sorting/searching, and legacy file backup. |

---

## 18. ALGORITHM AND PSEUDOCODE

### 18.1 Binary Search Pseudocode
```text
FUNCTION BinarySearch(arr, n, targetId, comparisons):
    low <- 0
    high <- n - 1
    comparisons <- 0
    WHILE low <= high DO
        mid <- low + (high - low) / 2
        comparisons <- comparisons + 1
        IF arr[mid].id == targetId THEN
            RETURN mid
        ELSE IF arr[mid].id < targetId THEN
            low <- mid + 1
        ELSE
            high <- mid - 1
        END IF
    END WHILE
    RETURN -1
END FUNCTION
```

### 18.2 BST Deletion Pseudocode
```text
FUNCTION DeleteBST(root, id, success):
    IF root == NULL THEN
        success <- 0
        RETURN NULL
    END IF
    IF id < root.data.id THEN
        root.left <- DeleteBST(root.left, id, success)
    ELSE IF id > root.data.id THEN
        root.right <- DeleteBST(root.right, id, success)
    ELSE
        success <- 1
        IF root.left == NULL THEN
            temp <- root.right
            FREE(root)
            RETURN temp
        ELSE IF root.right == NULL THEN
            temp <- root.left
            FREE(root)
            RETURN temp
        END IF
        successor <- FindMinNode(root.right)
        root.data <- successor.data
        root.right <- DeleteBST(root.right, successor.data.id, dummy)
    END IF
    RETURN root
END FUNCTION
```

### 18.3 System Flowchart
```mermaid
flowchart TD
    Start([Start SRSE]) --> Load[Load students.dat via FileHeader v3]
    Load --> CheckEmpty{studentCount == 0?}
    CheckEmpty -->|Yes| Demo[Load 5 Indian Demo Students & Save]
    CheckEmpty -->|No| SortArr[Sort Array & Reconstruct BST]
    Demo --> Menu[Display Main Menu & Total Students]
    SortArr --> Menu
    Menu --> Choice{User Choice 1-10}
    Choice -->|1, 6, 7| Mutate[Add / Update / Delete] --> Sync[Sync Array + BST + students.dat] --> Menu
    Choice -->|2, 3, 4, 5, 8, 9| Query[Display / Search / Traversals / Compare] --> Menu
    Choice -->|10| Cleanup[Save File + freeBST + Exit]
```

---

## 19. FILE HANDLING

Persistence is implemented in `src/file_handler.c` using binary file I/O (`"rb"` / `"wb"`):
- **Versioned Header (`FileHeader`)**: Every valid data file starts with `magic = 0x53525345` (`"SRSE"`), `version = 3`, and `count`.
- **Legacy Protection (`backupLegacyFile`)**: If `students.dat` contains an older single-subject (v1) or 6-subject (v2) layout, `loadRecordsFromFile()` detects the header mismatch, safely renames the old file to `students.dat.bak`, and initializes a fresh v3 database without reading misaligned bytes.
- **Synchronization**: Every add, update, or delete updates the array, rebuilds/updates the BST, and immediately writes `students.dat`. On startup, `students.dat` is read back into memory and the BST is reconstructed cleanly.

---

## 20. FIVE SUBJECT MARKS CALCULATION

1. Each student has 5 subject mark inputs (`marks[0]` through `marks[4]`), each validated within `[0.0, 100.0]`.
2. **Total Marks:** $\text{Total} = \sum_{i=0}^{4} \text{marks}[i]$ (maximum `500.0`).
3. **Percentage:** $\text{Percentage} = \left(\frac{\text{Total}}{500.0}\right) \times 100$.
4. **Grade Mapping (`calculateGradeAndPercentage`):**
   - `90.0 – 100.0%` $\rightarrow$ `A+`
   - `80.0 – 89.99%` $\rightarrow$ `A`
   - `70.0 – 79.99%` $\rightarrow$ `B`
   - `60.0 – 69.99%` $\rightarrow$ `C`
   - `50.0 – 59.99%` $\rightarrow$ `D`
   - `< 50.0%` $\rightarrow$ `F`

---

## 21. SAMPLE INPUT AND OUTPUT

### 21.1 Displaying Preloaded Demo Students
```text
=============================================
        STUDENT RECORD SEARCH ENGINE
=============================================
       DSA PROJECT | C PROGRAMMING
=============================================
Total Students: 5
---------------------------------------------
...
+------+--------------------+----------+-------+-------+-------+-------+-------+--------+------------+-------+
| ID   | Name               | Branch   | S1    | S2    | S3    | S4    | S5    | Total  | Percentage | Grade |
+------+--------------------+----------+-------+-------+-------+-------+-------+--------+------------+-------+
| 101  | Rahul Sharma       | CSE      |  85.0 |  90.0 |  78.0 |  88.0 |  92.0 |  433.0 |     86.60% | A     |
| 102  | Priya Verma        | CSE      |  92.0 |  95.0 |  89.0 |  94.0 |  90.0 |  460.0 |     92.00% | A+    |
| 103  | Arjun Singh        | IT       |  75.0 |  82.0 |  80.0 |  78.0 |  85.0 |  400.0 |     80.00% | A     |
| 104  | Sneha Gupta        | ECE      |  65.0 |  72.0 |  68.0 |  75.0 |  70.0 |  350.0 |     70.00% | B     |
| 105  | Aman Yadav         | CSE      |  55.0 |  60.0 |  58.0 |  62.0 |  65.0 |  300.0 |     60.00% | C     |
+------+--------------------+----------+-------+-------+-------+-------+-------+--------+------------+-------+
>> Total Records Listed: 5
```

### 21.2 Algorithm Benchmark Output (Target ID: `103`)
```text
========================================================================================
                  SEARCH ALGORITHM PERFORMANCE BENCHMARK RESULTS                        
========================================================================================
 Target Student ID  : 103
 Total Records (n)  : 5
 Current Tree Height: 5
 Search Status      : FOUND
+-----------------------+-------------+-------------+--------------+-----------+-----------+
| Algorithm             | Comparisons | Time (us)   | Status       | Best Case | Avg Case  |
+-----------------------+-------------+-------------+--------------+-----------+-----------+
| Linear Search         | 3           | 0.0052      | SUCCESS      | O(1)      | O(n)      |
| Binary Search         | 1           | 0.0030      | SUCCESS      | O(1)      | O(log n)  |
| BST Search            | 3           | 0.0042      | SUCCESS      | O(1)      | O(log n)* |
+-----------------------+-------------+-------------+--------------+-----------+-----------+
```

---

## 22. TESTING AND VALIDATION

The project includes both automated unit tests (`tests/test_suite.c`) and interactive CLI integration tests:
1. **5-Subject Calculation & Grading (`testGradeCalculation`)**: Verified `433.0/500` (`86.60%`, `A`) and all grade brackets (`A+`, `A`, `B`, `C`, `D`, `F`).
2. **BST Operations (`testBSTOperations`)**: Verified empty search, duplicate key rejection, existing/nonexistent lookups, and all three deletion cases (leaf, 1-child, 2-children).
3. **Sorting & Searching (`testSearchingAndSorting`)**: Verified Linear Search, QuickSort ordering, and Binary Search comparison counts.
4. **File Persistence & Legacy Backup (`testFilePersistence`)**: Verified binary save/reload, BST reconstruction, and automatic `.bak` creation on legacy files.
5. **Interactive CLI Flows**: Verified demo preloading (`101`–`105`), no duplicate preloading across restarts, adding (`106`), duplicate ID rejection (`101`), individual subject update, record deletion, and persistence across application restarts.

---

## 23. TIME AND SPACE COMPLEXITY

| Operation / Algorithm | Best Case | Average Case | Worst Case | Auxiliary Space |
|---|---|---|---|---|
| **Linear Search** | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ |
| **Binary Search** | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **BST Search** | $O(1)$ | $O(\log n)^*$ | $O(n)$ | $O(1)$ iterative |
| **BST Insertion** | $O(1)$ | $O(\log n)^*$ | $O(n)$ | $O(h)$ recursion stack |
| **BST Deletion** | $O(1)$ | $O(\log n)^*$ | $O(n)$ | $O(h)$ recursion stack |
| **QuickSort** | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ avg stack |
| **BST Traversals** | $O(n)$ | $O(n)$ | $O(n)$ | $O(h)$ recursion stack |

*\*BST average case assumes reasonably balanced insertion patterns.*

---

## 24. ADVANTAGES

- Clean modular C11 architecture (`include/`, `src/`, `tests/`, `documentation/`).
- Zero external libraries or database dependencies; portable standard C core.
- Safe input validation eliminating infinite `scanf` loops and buffer overflows.
- Synchronized array, BST, and disk persistence with legacy format backup.
- Real empirical comparison connecting theoretical asymptotic bounds to measured comparison counts and timings.

---

## 25. LIMITATIONS

- The BST does not perform automatic self-balancing rotations (AVL/Red-Black), so inserting strictly sequential IDs yields a skewed tree of height $n$.
- In-memory array capacity is bounded by `MAX_STUDENTS` (`1000`).
- High-resolution microsecond timing uses `<windows.h>` (`QueryPerformanceCounter`), which is Windows-specific.

---

## 26. FUTURE SCOPE

1. **Self-Balancing AVL / Red-Black Tree**: Guarantee $O(\log n)$ worst-case height regardless of insertion order.
2. **Dynamic Array Resizing**: Replace fixed `MAX_STUDENTS` array with `realloc()`-backed dynamic capacity.
3. **Secondary Key Indexing**: Support searching by Student Name or Branch using Hash Tables or Tries.
4. **CSV Export / Import**: Add interoperability with Excel and academic grading spreadsheets.

---

## 27. CONCLUSION

The **Student Record Search Engine (SRSE)** successfully integrates foundational Data Structures and Algorithms into a structured, resilient C11 software engineering project. By combining a dynamic Binary Search Tree, QuickSort-backed Binary Search, Linear Search, automated 5-subject grade computation, versioned file persistence, and empirical performance benchmarking inside a clean GitHub-ready repository layout, the project fulfills both practical software quality standards and B.Tech CSE academic rigor.
