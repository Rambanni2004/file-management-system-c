#ifndef FMS_H
#define FMS_H

#define NAME_LEN 50
#define DEPT_LEN 30
#define RECORDS_FILE "data/records.dat"

/* A single record stored in the binary records file. Fixed-width fields
 * keep every record the same size on disk, which is what lets us seek
 * directly to the Nth record instead of reading the whole file. */
typedef struct {
    int id;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    float salary;
    int active; /* 0 = deleted (soft delete), 1 = active */
} Record;

/* ---- records.c : binary-file record management ---- */
void addRecord(void);
void viewAllRecords(void);
int  searchRecordById(int id, Record *out, long *outOffset);
void searchRecordMenu(void);
void updateRecord(void);
void deleteRecord(void);
void sortRecordsById(void);
long countActiveRecords(void);

/* ---- fileops.c : general-purpose file handling utilities ---- */
void createTextFile(void);
void viewTextFile(void);
void appendTextFile(void);
void copyFile(void);
void renameFile(void);
void deleteFile(void);
void showFileInfo(void);

/* ---- util ---- */
void pause_console(void);
void clear_input_buffer(void);
void ensure_data_dir(void);

#endif
