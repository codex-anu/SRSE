#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_handler.h"

/* Helper to back up an incompatible or legacy data file safely */
static void backupLegacyFile(const char *filename) {
    char backupName[260];
    snprintf(backupName, sizeof(backupName), "%s.bak", filename);
    remove(backupName);
    if (rename(filename, backupName) == 0) {
        printf("[!] Notice: Legacy or incompatible data format detected in '%s'.\n", filename);
        printf("[*] Old data safely backed up to '%s'. Starting with a fresh database.\n", backupName);
    } else {
        printf("[!] Notice: Incompatible data format in '%s' (backup failed). Starting fresh.\n", filename);
    }
}

/* Saves student records into a versioned binary persistent file */
int saveRecordsToFile(const char *filename, const Student arr[], int n) {
    if (filename == NULL) return 0;

    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("[!] Error: Could not open file '%s' for writing.\n", filename);
        return 0;
    }

    FileHeader header;
    header.magic = FILE_MAGIC;
    header.version = FILE_FORMAT_VERSION;
    header.count = n;

    /* Write versioned header */
    if (fwrite(&header, sizeof(FileHeader), 1, fp) != 1) {
        printf("[!] Error: Failed to write file header.\n");
        fclose(fp);
        return 0;
    }

    /* Write student records array */
    if (n > 0 && arr != NULL) {
        size_t written = fwrite(arr, sizeof(Student), (size_t)n, fp);
        if (written != (size_t)n) {
            printf("[!] Warning: Partial write detected. Expected %d, wrote %zu.\n", n, written);
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

/* Loads student records from versioned persistent file and reconstructs BST */
int loadRecordsFromFile(const char *filename, Student arr[], int *n, BSTNode **bstRoot) {
    if (filename == NULL || arr == NULL || n == NULL || bstRoot == NULL) {
        return 0;
    }

    /* Free any pre-existing BST */
    if (*bstRoot != NULL) {
        freeBST(*bstRoot);
        *bstRoot = NULL;
    }
    *n = 0;

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        /* File does not exist yet (clean first run) */
        return 1;
    }

    /* Check if file is completely empty */
    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    if (fileSize <= 0) {
        fclose(fp);
        return 1;
    }
    rewind(fp);

    FileHeader header;
    if (fread(&header, sizeof(FileHeader), 1, fp) != 1 ||
        header.magic != FILE_MAGIC ||
        header.version != FILE_FORMAT_VERSION) {
        /* Legacy v1 single-subject file or unrecognized format */
        fclose(fp);
        backupLegacyFile(filename);
        return 1;
    }

    if (header.count < 0 || header.count > MAX_STUDENTS) {
        printf("[!] Warning: Corrupted record count detected (%d). Starting fresh.\n", header.count);
        fclose(fp);
        backupLegacyFile(filename);
        return 0;
    }

    int loaded = 0;
    for (int i = 0; i < header.count; i++) {
        Student s;
        if (fread(&s, sizeof(Student), 1, fp) != 1) {
            printf("[!] Warning: Unexpected EOF while reading record #%d.\n", i + 1);
            break;
        }

        /* Recompute derived totals to guarantee integrity */
        calculateGradeAndPercentage(&s);

        /* Reconstruct BST and verify uniqueness */
        int success = 0;
        *bstRoot = insertBST(*bstRoot, &s, &success);
        if (success) {
            arr[loaded++] = s;
        } else {
            printf("[!] Warning: Skipped duplicate ID %d found in data file.\n", s.id);
        }
    }

    *n = loaded;
    fclose(fp);
    return 1;
}
