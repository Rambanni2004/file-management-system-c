#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "../include/fms.h"

#define PATH_LEN 256

/* Create a directory for generated data if it doesn't already exist.
 * Uses mkdir() from sys/stat.h (POSIX). */
void ensure_data_dir(void) {
    struct stat st = {0};
    if (stat("data", &st) == -1) {
        mkdir("data", 0755);
    }
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }
}

void pause_console(void) {
    printf("\nPress Enter to continue...");
    /* If a previous scanf/fgets already consumed the trailing newline,
     * this call blocks and waits for the user's Enter key. If stray
     * characters are still pending in the buffer, it discards them
     * instead of double-consuming input. Either way, exactly one
     * Enter press is needed here. */
    clear_input_buffer();
}

/* Create a brand new plain-text file and write user-supplied lines into it. */
void createTextFile(void) {
    ensure_data_dir();
    char filename[PATH_LEN];
    printf("\nFile name to create (inside data/): ");
    fgets(filename, PATH_LEN, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    char fullPath[PATH_LEN + 8];
    snprintf(fullPath, sizeof(fullPath), "data/%s", filename);

    FILE *fp = fopen(fullPath, "w");
    if (!fp) { perror("Could not create file"); return; }

    printf("Type lines of text. Enter a single '.' on its own line to finish.\n");
    char line[512];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, ".\n") == 0 || strcmp(line, ".") == 0) break;
        fputs(line, fp);
    }
    fclose(fp);
    printf("Wrote %s\n", fullPath);
}

/* Read and print an existing file's contents line by line. */
void viewTextFile(void) {
    char filename[PATH_LEN];
    printf("\nFile name to view (inside data/): ");
    fgets(filename, PATH_LEN, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    char fullPath[PATH_LEN + 8];
    snprintf(fullPath, sizeof(fullPath), "data/%s", filename);

    FILE *fp = fopen(fullPath, "r");
    if (!fp) { perror("Could not open file"); return; }

    char line[512];
    printf("\n--- %s ---\n", fullPath);
    while (fgets(line, sizeof(line), fp)) {
        fputs(line, stdout);
    }
    printf("--- end ---\n");
    fclose(fp);
}

/* Append additional lines to an existing (or new) file without truncating it. */
void appendTextFile(void) {
    char filename[PATH_LEN];
    printf("\nFile name to append to (inside data/): ");
    fgets(filename, PATH_LEN, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    char fullPath[PATH_LEN + 8];
    snprintf(fullPath, sizeof(fullPath), "data/%s", filename);

    FILE *fp = fopen(fullPath, "a");
    if (!fp) { perror("Could not open file"); return; }

    printf("Type lines to append. Enter a single '.' on its own line to finish.\n");
    char line[512];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, ".\n") == 0 || strcmp(line, ".") == 0) break;
        fputs(line, fp);
    }
    fclose(fp);
    printf("Appended to %s\n", fullPath);
}

/* Copy a file byte-for-byte using binary mode, in fixed-size chunks so it
 * works for text or binary content of any size. */
void copyFile(void) {
    char src[PATH_LEN], dst[PATH_LEN];
    printf("\nSource file name (inside data/): ");
    fgets(src, PATH_LEN, stdin);
    src[strcspn(src, "\n")] = '\0';
    printf("Destination file name (inside data/): ");
    fgets(dst, PATH_LEN, stdin);
    dst[strcspn(dst, "\n")] = '\0';

    char srcPath[PATH_LEN + 8], dstPath[PATH_LEN + 8];
    snprintf(srcPath, sizeof(srcPath), "data/%s", src);
    snprintf(dstPath, sizeof(dstPath), "data/%s", dst);

    FILE *in = fopen(srcPath, "rb");
    if (!in) { perror("Could not open source"); return; }
    FILE *out = fopen(dstPath, "wb");
    if (!out) { perror("Could not create destination"); fclose(in); return; }

    char buffer[4096];
    size_t n;
    while ((n = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        fwrite(buffer, 1, n, out);
    }
    fclose(in);
    fclose(out);
    printf("Copied %s -> %s\n", srcPath, dstPath);
}

/* Rename a file using the standard library's rename(). */
void renameFile(void) {
    char oldName[PATH_LEN], newName[PATH_LEN];
    printf("\nCurrent file name (inside data/): ");
    fgets(oldName, PATH_LEN, stdin);
    oldName[strcspn(oldName, "\n")] = '\0';
    printf("New file name: ");
    fgets(newName, PATH_LEN, stdin);
    newName[strcspn(newName, "\n")] = '\0';

    char oldPath[PATH_LEN + 8], newPath[PATH_LEN + 8];
    snprintf(oldPath, sizeof(oldPath), "data/%s", oldName);
    snprintf(newPath, sizeof(newPath), "data/%s", newName);

    if (rename(oldPath, newPath) == 0) {
        printf("Renamed %s -> %s\n", oldPath, newPath);
    } else {
        perror("Rename failed");
    }
}

/* Delete a file using the standard library's remove(). */
void deleteFile(void) {
    char filename[PATH_LEN];
    printf("\nFile name to delete (inside data/): ");
    fgets(filename, PATH_LEN, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    char fullPath[PATH_LEN + 8];
    snprintf(fullPath, sizeof(fullPath), "data/%s", filename);

    if (remove(fullPath) == 0) {
        printf("Deleted %s\n", fullPath);
    } else {
        perror("Delete failed");
    }
}

/* Show basic metadata about a file using stat(). */
void showFileInfo(void) {
    char filename[PATH_LEN];
    printf("\nFile name (inside data/): ");
    fgets(filename, PATH_LEN, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    char fullPath[PATH_LEN + 8];
    snprintf(fullPath, sizeof(fullPath), "data/%s", filename);

    struct stat st;
    if (stat(fullPath, &st) != 0) { perror("Could not stat file"); return; }

    printf("\nPath:  %s\n", fullPath);
    printf("Size:  %ld bytes\n", (long)st.st_size);
    printf("Type:  %s\n", S_ISDIR(st.st_mode) ? "directory" : "regular file");
}
