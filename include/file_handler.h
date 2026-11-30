#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "student.h"
#include "bst.h"

#define DEFAULT_DATA_FILE "students.dat"
#define FILE_MAGIC 0x53525345u /* 'SRSE' */
#define FILE_FORMAT_VERSION 3 /* v3: 5-subject schema */

/* Versioned binary file header to prevent legacy format misreads */
typedef struct {
    unsigned int magic;
    int version;
    int count;
} FileHeader;

/* File persistence operations */
int saveRecordsToFile(const char *filename, const Student arr[], int n);
int loadRecordsFromFile(const char *filename, Student arr[], int *n, BSTNode **bstRoot);

#endif /* FILE_HANDLER_H */
