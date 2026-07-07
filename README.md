# File Management System (C)

A menu-driven console project demonstrating **C file handling** — binary
record storage and general-purpose text file operations — built with the
standard C library only (`stdio.h`, `stdlib.h`, `string.h`, `sys/stat.h`).

## Features

**Records** — a fixed-size `Record` struct persisted in a binary file
(`data/records.dat`), manipulated with `fopen`, `fread`, `fwrite`, and
`fseek`:
- Add a record
- View all records
- Search by ID
- Update a record (seeks to its exact byte offset and rewrites it)
- Delete a record (soft delete via an `active` flag)
- Sort records by ID

**Files** — general file-handling utilities on plain-text files inside
`data/`, using `fopen`, `fgets`/`fputs`, `remove`, `rename`, and `stat`:
- Create a text file
- View a text file
- Append to a text file
- Copy a file
- Rename a file
- Delete a file
- Show file info (size, type)

## Project layout

```
file-management-system-c/
├── include/
│   └── fms.h          # struct + function declarations
├── src/
│   ├── main.c         # menu loop
│   ├── records.c      # binary record CRUD
│   └── fileops.c       # text file utilities
├── Makefile
├── .gitignore
└── README.md
```

## Build & run

Requires `gcc` (or any C11 compiler) and `make`.

```bash
make        # builds the `fms` binary
make run    # builds and runs it
make clean  # removes the binary and generated data/
```

Or compile directly:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude -o fms src/main.c src/records.c src/fileops.c
./fms
```

All data is written under `data/` (created automatically on first run),
which is git-ignored so your repo stays clean of generated files.

## Adding this to your GitHub

From inside this folder:

```bash
git init
git add .
git commit -m "Initial commit: file management system in C"
git branch -M main
git remote add origin https://github.com/<your-username>/<your-repo>.git
git push -u origin main
```

Replace `<your-username>/<your-repo>` with your actual GitHub repository.
If the repo doesn't exist yet, create an empty one on GitHub first (no
README/license, to avoid a merge conflict), then run the commands above.

## Notes on the file-handling techniques used

- **Fixed-size binary records** let the program `fseek` directly to the
  Nth record instead of scanning the whole file for updates/deletes.
- **Soft deletes** (an `active` flag) avoid the complexity of shifting
  bytes around in a fixed-record file.
- **Sort** loads active records into memory, sorts with `qsort`, and
  rewrites the file — simple and fine at the scale a console tool like
  this deals with.
- Text utilities use buffered chunked I/O (`fread`/`fwrite` in 4KB
  chunks for copy) so they work regardless of file size.
