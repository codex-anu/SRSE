#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* Clears the standard input stream buffer */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Discard characters until newline or EOF */
    }
}

/* Calculates total marks, percentage, and assigns letter grade */
void calculateGradeAndPercentage(Student *s) {
    if (s == NULL) return;

    float total = 0.0f;
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        total += s->marks[i];
    }

    s->totalMarks = total;
    s->percentage = (total / MAX_TOTAL_MARKS) * 100.0f;

    if (s->percentage >= 90.0f) {
        strcpy(s->grade, "A+");
    } else if (s->percentage >= 80.0f) {
        strcpy(s->grade, "A");
    } else if (s->percentage >= 70.0f) {
        strcpy(s->grade, "B");
    } else if (s->percentage >= 60.0f) {
        strcpy(s->grade, "C");
    } else if (s->percentage >= 50.0f) {
        strcpy(s->grade, "D");
    } else {
        strcpy(s->grade, "F");
    }
}

/* Prompts and validates marks for all 6 subjects, then recalculates results */
void inputAllSubjectMarks(Student *s) {
    if (s == NULL) return;

    printf("\nEnter marks (0.0 - %.1f):\n", MAX_MARKS_PER_SUBJECT);
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        char prompt[32];
        snprintf(prompt, sizeof(prompt), "  Subject %d: ", i + 1);
        s->marks[i] = getValidFloat(prompt, 0.0f, MAX_MARKS_PER_SUBJECT);
    }
    calculateGradeAndPercentage(s);
}

/* Reads a validated integer within [minVal, maxVal] */
int getValidInt(const char *prompt, int minVal, int maxVal) {
    int val;
    int itemsRead;
    while (1) {
        printf("%s", prompt);
        itemsRead = scanf("%d", &val);
        if (itemsRead != 1) {
            printf("[!] Invalid input. Please enter a valid number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        if (val < minVal || val > maxVal) {
            printf("[!] Value must be between %d and %d. Please try again.\n", minVal, maxVal);
            continue;
        }
        return val;
    }
}

/* Reads a validated float within [minVal, maxVal] */
float getValidFloat(const char *prompt, float minVal, float maxVal) {
    float val;
    int itemsRead;
    while (1) {
        printf("%s", prompt);
        itemsRead = scanf("%f", &val);
        if (itemsRead != 1) {
            printf("[!] Invalid input. Please enter a valid decimal number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        if (val < minVal || val > maxVal) {
            printf("[!] Value must be between %.2f and %.2f. Please try again.\n", minVal, maxVal);
            continue;
        }
        return val;
    }
}

/* Reads a non-empty string up to maxLen - 1 chars */
void getValidString(const char *prompt, char *buffer, int maxLen) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, maxLen, stdin) != NULL) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
                len--;
            }
            if (len > 0) {
                return;
            }
        }
        printf("[!] Field cannot be empty. Please enter text.\n");
    }
}

/* Prints table header for tabular record listing */
void printTableHeader(void) {
    printf("+------+--------------------+----------+-------+-------+-------+-------+-------+--------+------------+-------+\n");
    printf("| %-4s | %-18s | %-8s | %-5s | %-5s | %-5s | %-5s | %-5s | %-6s | %-10s | %-5s |\n",
           "ID", "Name", "Branch", "S1", "S2", "S3", "S4", "S5", "Total", "Percentage", "Grade");
    printf("+------+--------------------+----------+-------+-------+-------+-------+-------+--------+------------+-------+\n");
}

/* Prints a single student row in tabular format */
void printStudentRow(const Student *s) {
    if (s == NULL) return;
    printf("| %-4d | %-18.18s | %-8.8s | %5.1f | %5.1f | %5.1f | %5.1f | %5.1f | %6.1f | %9.2f%% | %-5s |\n",
           s->id, s->name, s->course,
           s->marks[0], s->marks[1], s->marks[2], s->marks[3], s->marks[4],
           s->totalMarks, s->percentage, s->grade);
}

/* Prints table footer */
void printTableFooter(void) {
    printf("+------+--------------------+----------+-------+-------+-------+-------+-------+--------+------------+-------+\n");
}

/* Prints a single student record as a formatted detailed card */
void printStudentCard(const Student *s) {
    if (s == NULL) {
        printf("[!] Null student record pointer.\n");
        return;
    }
    printf("\n+-------------------------------------------------------------+\n");
    printf("|                     STUDENT RECORD CARD                     |\n");
    printf("+-------------------------------------------------------------+\n");
    printf("  Student ID      : %d\n", s->id);
    printf("  Full Name       : %s\n", s->name);
    printf("  Age             : %d years\n", s->age);
    printf("  Course / Branch : %s\n", s->course);
    printf("  Semester        : %d\n", s->semester);
    printf("  --- Subject Marks (out of 100 each) ---\n");
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        printf("  Subject %d Marks : %.2f\n", i + 1, s->marks[i]);
    }
    printf("  ---------------------------------------\n");
    printf("  Total Marks     : %.2f / %.0f\n", s->totalMarks, MAX_TOTAL_MARKS);
    printf("  Percentage      : %.2f%%\n", s->percentage);
    printf("  Grade Assigned  : %s\n", s->grade);
    printf("+-------------------------------------------------------------+\n\n");
}
