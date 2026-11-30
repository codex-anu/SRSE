# Student Record Search Engine (SRSE)

A menu-driven **Data Structures and Algorithms (DSA)** CLI application written in **C (C11)** demonstrating Binary Search Trees (BST), Binary Search, Linear Search, QuickSort, and persistent binary file handling.

---

## Project Overview

The **Student Record Search Engine (SRSE)** manages student academic records in memory using both a **Binary Search Tree** (keyed by unique Student ID) and a **sorted contiguous array**, kept synchronized with persistent disk storage (`students.dat`). It provides a dedicated empirical benchmarking mode to compare the real-time comparison counts and execution latency of **BST Search**, **Binary Search**, and **Linear Search**.

---

## Key Features

- **CRUD Record Management**: Add, display, update, and delete student records with duplicate Student ID prevention.
- **Five-Subject Automated Grading**: Validates marks (`0`–`100`) across 5 subjects and automatically calculates Total (`/ 500`), Percentage, and Grade.
- **Binary Search Tree (BST)**: Dynamic pointer-based insertion, lookup, 3-case deletion (leaf, one child, two children), traversals (Inorder, Preorder, Postorder), and 2D console tree visualization.
- **Array Searching & Sorting**: QuickSort (Lomuto partition) paired with iterative Binary Search and Linear Search.
- **Search Performance Comparison**: Side-by-side comparison of comparisons made, search status, execution time ($\mu\text{s}$), and theoretical complexity.
- **Persistent File Storage**: Versioned binary file storage (`students.dat`) with safe legacy backup (`students.dat.bak`) and automatic BST reconstruction on startup.
- **Demo Preloading**: Automatically preloads 5 realistic Indian demo student records when the database is empty.

---

## Technologies Used

- **Language**: C (ISO C11 standard)
- **Compiler**: GCC (MinGW on Windows / GCC on Linux & macOS)
- **Libraries**: Standard C Library (`stdio.h`, `stdlib.h`, `string.h`) and Windows high-resolution timer (`windows.h`)
- **Storage**: Binary File I/O (`fopen`, `fread`, `fwrite`)

---

## DSA Concepts Implemented

- **Binary Search Tree (BST)**: Recursive insertion, iterative search, 3-case node deletion using inorder successor, Inorder/Preorder/Postorder traversals, tree height & node metrics, and recursive memory cleanup (`freeBST`).
- **QuickSort**: In-place $O(n \log n)$ average-case sorting by Student ID.
- **Binary Search**: $O(\log n)$ divide-and-conquer search on the sorted student array.
- **Linear Search**: $O(n)$ sequential baseline search.
- **Dynamic Memory & Structures**: `struct` records, dynamic `BSTNode` allocation (`malloc` / `free`), and zero memory leaks.

---

## Five Subject Marks System

Each student record stores marks (`0.0` to `100.0`) across **5 subjects** (`MAX_TOTAL_MARKS = 500`):

- **Total Marks**: $\text{S1} + \text{S2} + \text{S3} + \text{S4} + \text{S5}$ (out of `500`)
- **Percentage**: $(\text{Total} / 500.0) \times 100$

| Percentage Range | Grade |
|---|---|
| `90.00% – 100.00%` | **A+** |
| `80.00% – 89.99%` | **A** |
| `70.00% – 79.99%` | **B** |
| `60.00% – 69.99%` | **C** |
| `50.00% – 59.99%` | **D** |
| `Below 50.00%` | **F** |

---

## Demo Student Records

When launched with an empty database, SRSE automatically preloads 5 demo records:

| ID | Name | Age | Branch | Sem | S1 | S2 | S3 | S4 | S5 | Total | Percentage | Grade |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 101 | Rahul Sharma | 20 | CSE | 3 | 85 | 90 | 78 | 88 | 92 | 433.0 | 86.60% | A |
| 102 | Priya Verma | 19 | CSE | 3 | 92 | 95 | 89 | 94 | 90 | 460.0 | 92.00% | A+ |
| 103 | Arjun Singh | 20 | IT | 3 | 75 | 82 | 80 | 78 | 85 | 400.0 | 80.00% | A |
| 104 | Sneha Gupta | 19 | ECE | 3 | 65 | 72 | 68 | 75 | 70 | 350.0 | 70.00% | B |
| 105 | Aman Yadav | 21 | CSE | 3 | 55 | 60 | 58 | 62 | 65 | 300.0 | 60.00% | C |

---

## Project Folder Structure

```text
SRSE/
│
├── README.md
│
├── src/
│   ├── main.c
│   ├── student.c
│   ├── bst.c
│   ├── searching.c
│   ├── file_handler.c
│   └── performance.c
│
├── include/
│   ├── student.h
│   ├── bst.h
│   ├── searching.h
│   ├── file_handler.h
│   └── performance.h
│
├── tests/
│   └── test_suite.c
│
├── documentation/
│   └── PROJECT_DOCUMENTATION.md
│
├── students.dat
└── students.dat.bak
```

---

## Installation Requirements

- **Operating System**: Windows (PowerShell / Command Prompt)
- **Compiler**: GCC (MinGW) supporting C11 (`-std=c11`)

---

## Compilation Instructions

Run from the project root directory (`SRSE/`):

```powershell
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/student.c src/bst.c src/searching.c src/file_handler.c src/performance.c -o srse.exe
```

---

## Execution Instructions

```powershell
.\srse.exe
```

---

## Menu Options

```text
=============================================
        STUDENT RECORD SEARCH ENGINE
=============================================
Total Students: 5
---------------------------------------------
 1. Add Student Record
 2. Display All Students
 3. Search Student Using BST
 4. Search Student Using Binary Search
 5. Search Student Using Linear Search
 6. Update Student Record
 7. Delete Student Record
 8. Display BST Traversals
 9. Compare Searching Algorithms
 10. Exit
=============================================
```

---

## Searching Algorithms Comparison

Option **9 (Compare Searching Algorithms)** executes **Linear Search**, **Binary Search**, and **BST Search** against a target Student ID and reports:

- Exact number of key comparisons made by each algorithm
- Search outcome (`SUCCESS` / `NOT FOUND`)
- Average execution time in microseconds ($\mu\text{s}$) measured across `50,000` benchmark iterations using `QueryPerformanceCounter`
- Current BST height alongside total records (`n`)

---

## Time Complexity Table

| Algorithm | Best Case | Average Case | Worst Case | Space Complexity |
|---|---|---|---|---|
| **Linear Search** | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ |
| **Binary Search** | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |
| **BST Search** | $O(1)$ | $O(\log n)^*$ | $O(n)$ | $O(1)$ iterative / $O(h)$ recursive |

*\*BST average-case $O(\log n)$ assumes reasonably balanced insertion; strictly sorted insertions produce a skewed tree of height $n$ yielding $O(n)$ worst-case search.*

---

## Testing Instructions

Compile and run the automated unit and persistence test suite from the project root:

```powershell
gcc -Wall -Wextra -std=c11 -Iinclude tests/test_suite.c src/student.c src/bst.c src/searching.c src/file_handler.c src/performance.c -o test_suite.exe
.\test_suite.exe
```

For full academic documentation (architecture, algorithms, pseudocode, flowcharts, and complexity proofs), see [documentation/PROJECT_DOCUMENTATION.md](documentation/PROJECT_DOCUMENTATION.md).

---
## Author

**Anuj Chandel**

- GitHub: [@codex-anu](https://github.com/codex-anu)

B.Tech Computer Science & Engineering

Project: Student Record Search Engine (SRSE)  
Domain: Data Structures and Algorithms  
Language: C
