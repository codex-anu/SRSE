#ifndef STUDENT_H
#define STUDENT_H

#define MAX_NAME_LEN 50
#define MAX_COURSE_LEN 50
#define MAX_GRADE_LEN 5
#define MAX_STUDENTS 1000
#define NUM_SUBJECTS 5
#define MAX_MARKS_PER_SUBJECT 100.0f
#define MAX_TOTAL_MARKS (NUM_SUBJECTS * MAX_MARKS_PER_SUBJECT)

/* Structure representing a complete Student Record */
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

/* Utility & Validation Functions */
void calculateGradeAndPercentage(Student *s);
void inputAllSubjectMarks(Student *s);
void printStudentRow(const Student *s);
void printStudentCard(const Student *s);
void printTableHeader(void);
void printTableFooter(void);

/* Input validation helpers */
int getValidInt(const char *prompt, int minVal, int maxVal);
float getValidFloat(const char *prompt, float minVal, float maxVal);
void getValidString(const char *prompt, char *buffer, int maxLen);
void clearInputBuffer(void);

#endif /* STUDENT_H */
