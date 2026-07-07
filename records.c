#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/fms.h"

/* Add a new record to the end of the binary records file. */
void addRecord(void) {
    ensure_data_dir();
    FILE *fp = fopen(RECORDS_FILE, "ab");
    if (!fp) {
        perror("Could not open records file");
        return;
    }

    Record r;
    printf("\n-- Add record --\n");
    printf("ID: ");
    if (scanf("%d", &r.id) != 1) { clear_input_buffer(); printf("Invalid ID.\n"); fclose(fp); return; }
    clear_input_buffer();

    printf("Name: ");
    fgets(r.name, NAME_LEN, stdin);
    r.name[strcspn(r.name, "\n")] = '\0';

    printf("Department: ");
    fgets(r.department, DEPT_LEN, stdin);
    r.department[strcspn(r.department, "\n")] = '\0';

    printf("Salary: ");
    if (scanf("%f", &r.salary) != 1) { clear_input_buffer(); printf("Invalid salary.\n"); fclose(fp); return; }
    clear_input_buffer();

    r.active = 1;

    fwrite(&r, sizeof(Record), 1, fp);
    fclose(fp);
    printf("Record added.\n");
}

/* Print every active record in the file. */
void viewAllRecords(void) {
    FILE *fp = fopen(RECORDS_FILE, "rb");
    if (!fp) {
        printf("No records file yet. Add a record first.\n");
        return;
    }

    Record r;
    int found = 0;
    printf("\n%-6s %-20s %-15s %-10s\n", "ID", "Name", "Department", "Salary");
    printf("------------------------------------------------------------\n");
    while (fread(&r, sizeof(Record), 1, fp) == 1) {
        if (r.active) {
            printf("%-6d %-20s %-15s %-10.2f\n", r.id, r.name, r.department, r.salary);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("(no active records)\n");
}

/* Locate a record by ID. If found, copies it into *out and reports its byte
 * offset in *outOffset (needed by update/delete to seek back and rewrite
 * just that record). Returns 1 if found, 0 otherwise. */
int searchRecordById(int id, Record *out, long *outOffset) {
    FILE *fp = fopen(RECORDS_FILE, "rb");
    if (!fp) return 0;

    Record r;
    long offset = 0;
    while (fread(&r, sizeof(Record), 1, fp) == 1) {
        if (r.active && r.id == id) {
            *out = r;
            if (outOffset) *outOffset = offset;
            fclose(fp);
            return 1;
        }
        offset += sizeof(Record);
    }
    fclose(fp);
    return 0;
}

void searchRecordMenu(void) {
    int id;
    printf("\nEnter ID to search: ");
    if (scanf("%d", &id) != 1) { clear_input_buffer(); printf("Invalid ID.\n"); return; }
    clear_input_buffer();

    Record r;
    if (searchRecordById(id, &r, NULL)) {
        printf("Found -> ID: %d | Name: %s | Dept: %s | Salary: %.2f\n",
               r.id, r.name, r.department, r.salary);
    } else {
        printf("No active record with ID %d.\n", id);
    }
}

/* Update a record in place: seek to its offset and overwrite it. This works
 * because every Record is a fixed size, so rewriting one never disturbs
 * its neighbors. */
void updateRecord(void) {
    int id;
    printf("\nEnter ID to update: ");
    if (scanf("%d", &id) != 1) { clear_input_buffer(); printf("Invalid ID.\n"); return; }
    clear_input_buffer();

    Record r;
    long offset;
    if (!searchRecordById(id, &r, &offset)) {
        printf("No active record with ID %d.\n", id);
        return;
    }

    printf("New name (%s): ", r.name);
    fgets(r.name, NAME_LEN, stdin);
    r.name[strcspn(r.name, "\n")] = '\0';

    printf("New department (%s): ", r.department);
    fgets(r.department, DEPT_LEN, stdin);
    r.department[strcspn(r.department, "\n")] = '\0';

    printf("New salary (%.2f): ", r.salary);
    char buf[32];
    fgets(buf, sizeof(buf), stdin);
    if (buf[0] != '\n') r.salary = (float)atof(buf);

    FILE *fp = fopen(RECORDS_FILE, "r+b");
    if (!fp) { printf("Could not reopen records file.\n"); return; }
    fseek(fp, offset, SEEK_SET);
    fwrite(&r, sizeof(Record), 1, fp);
    fclose(fp);
    printf("Record updated.\n");
}

/* Soft delete: flip the active flag rather than physically removing bytes.
 * Simpler and safer than rewriting the whole file, at the cost of leaving
 * a "tombstoned" record behind (a normal tradeoff in fixed-record files). */
void deleteRecord(void) {
    int id;
    printf("\nEnter ID to delete: ");
    if (scanf("%d", &id) != 1) { clear_input_buffer(); printf("Invalid ID.\n"); return; }
    clear_input_buffer();

    Record r;
    long offset;
    if (!searchRecordById(id, &r, &offset)) {
        printf("No active record with ID %d.\n", id);
        return;
    }

    r.active = 0;
    FILE *fp = fopen(RECORDS_FILE, "r+b");
    if (!fp) { printf("Could not reopen records file.\n"); return; }
    fseek(fp, offset, SEEK_SET);
    fwrite(&r, sizeof(Record), 1, fp);
    fclose(fp);
    printf("Record %d deleted.\n", id);
}

static int compareById(const void *a, const void *b) {
    const Record *ra = (const Record *)a;
    const Record *rb = (const Record *)b;
    return ra->id - rb->id;
}

/* Load every active record into memory, sort it, and rewrite the file.
 * Fine for the small record counts this kind of console tool deals with;
 * a production system would sort with an external merge sort instead. */
void sortRecordsById(void) {
    FILE *fp = fopen(RECORDS_FILE, "rb");
    if (!fp) { printf("No records file yet.\n"); return; }

    Record *all = NULL;
    size_t count = 0, cap = 0;
    Record r;
    while (fread(&r, sizeof(Record), 1, fp) == 1) {
        if (!r.active) continue;
        if (count == cap) {
            cap = cap ? cap * 2 : 8;
            all = realloc(all, cap * sizeof(Record));
        }
        all[count++] = r;
    }
    fclose(fp);

    if (count == 0) { printf("No active records to sort.\n"); free(all); return; }

    qsort(all, count, sizeof(Record), compareById);

    FILE *out = fopen(RECORDS_FILE, "wb");
    if (!out) { printf("Could not rewrite records file.\n"); free(all); return; }
    fwrite(all, sizeof(Record), count, out);
    fclose(out);
    free(all);
    printf("Sorted %zu record(s) by ID.\n", count);
}

long countActiveRecords(void) {
    FILE *fp = fopen(RECORDS_FILE, "rb");
    if (!fp) return 0;
    Record r;
    long count = 0;
    while (fread(&r, sizeof(Record), 1, fp) == 1) {
        if (r.active) count++;
    }
    fclose(fp);
    return count;
}
