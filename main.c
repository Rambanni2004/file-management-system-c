#include <stdio.h>
#include "../include/fms.h"

static void printBanner(void) {
    printf("\n============================================\n");
    printf("     FILE MANAGEMENT SYSTEM (C)\n");
    printf("============================================\n");
}

static void printMenu(void) {
    printf("\n-- Records (data/records.dat, binary) --\n");
    printf(" 1. Add record\n");
    printf(" 2. View all records\n");
    printf(" 3. Search record by ID\n");
    printf(" 4. Update record\n");
    printf(" 5. Delete record\n");
    printf(" 6. Sort records by ID\n");
    printf("\n-- Files (plain-text utilities) --\n");
    printf(" 7. Create a text file\n");
    printf(" 8. View a text file\n");
    printf(" 9. Append to a text file\n");
    printf("10. Copy a file\n");
    printf("11. Rename a file\n");
    printf("12. Delete a file\n");
    printf("13. Show file info\n");
    printf("\n 0. Exit\n");
    printf("Choose an option: ");
}

int main(void) {
    ensure_data_dir();
    printBanner();

    int choice;
    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Please enter a number.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:  addRecord(); break;
            case 2:  viewAllRecords(); break;
            case 3:  searchRecordMenu(); break;
            case 4:  updateRecord(); break;
            case 5:  deleteRecord(); break;
            case 6:  sortRecordsById(); break;
            case 7:  createTextFile(); break;
            case 8:  viewTextFile(); break;
            case 9:  appendTextFile(); break;
            case 10: copyFile(); break;
            case 11: renameFile(); break;
            case 12: deleteFile(); break;
            case 13: showFileInfo(); break;
            case 0:  printf("Goodbye.\n"); break;
            default: printf("Not a valid option.\n");
        }

        if (choice != 0) pause_console();

    } while (choice != 0);

    return 0;
}
