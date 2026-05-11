# Ncurses File Manager

![C](https://img.shields.io/badge/C-Systems%20Programming-A8B9CC?style=flat-square&logo=c&logoColor=black)
![ncurses](https://img.shields.io/badge/UI-ncurses-111827?style=flat-square)
![Linux](https://img.shields.io/badge/Platform-Linux-FCC624?style=flat-square&logo=linux&logoColor=black)
![Make](https://img.shields.io/badge/Build-Make-427819?style=flat-square)
![Docker](https://img.shields.io/badge/Docker-Supported-2496ED?style=flat-square&logo=docker&logoColor=white)
![Tests](https://img.shields.io/badge/Tests-Check%20Framework-success?style=flat-square)

A terminal-based file manager written in C using `ncurses`.

This project implements a small keyboard-driven TUI file manager for Linux. It supports directory navigation, file copy, move, rename, and delete operations directly inside the terminal.

---

## Features

- terminal user interface built with `ncurses`
- keyboard-based navigation
- current directory display
- file and directory listing
- file size display
- last modified timestamp display
- directory highlighting
- selected-row highlighting
- copy files
- move files
- rename files
- delete files with confirmation
- unit tests for core file operations
- Makefile-based build system
- Dockerized build and test environment

---

## Why This Project Exists

This project is a small systems-programming exercise focused on:

- working with POSIX file APIs
- building terminal user interfaces in C
- separating UI code from file-operation logic
- handling real filesystem operations safely
- writing tests for C code
- using Make and Docker for reproducible builds

It is intentionally simple, but it demonstrates the structure of a real C terminal application.

---

## Architecture

```text
Terminal
   │
   ▼
ncurses UI
   │
   ├── keyboard input
   ├── selected row state
   ├── file list rendering
   └── status/prompt messages
   │
   ▼
File Manager Core
   │
   ├── load_dir()
   ├── copy_file()
   ├── move_file()
   ├── delete_file()
   ├── is_directory()
   └── free_entries()
   │
   ▼
POSIX Filesystem APIs
   │
   ├── opendir / readdir
   ├── stat
   ├── open / read / write
   ├── rename
   └── remove
```

---

## Repository Layout

```text
.
├── src/
│   ├── main.c              # ncurses UI loop and keyboard handling
│   ├── fm.c                # file-manager core logic
│   └── fm.h                # shared structs and function declarations
│
├── tests/
│   └── test_main.c         # unit tests using Check
│
├── Makefile                # build, test, clean targets
├── Dockerfile              # reproducible Debian build/test environment
└── README.md
```

---

## Keyboard Controls

```text
↑ / ↓      move selection
Enter      open selected directory
c          copy selected file
m          move selected file
r          rename selected file
d          delete selected file
q          quit
```

---

## Build Requirements

On Debian/Ubuntu:

```bash
sudo apt-get update
sudo apt-get install -y build-essential libncurses-dev check libsubunit-dev pkg-config
```

Required tools/libraries:

- GCC
- Make
- ncurses
- Check unit testing framework
- POSIX-compatible Linux environment

---

## Build

```bash
make
```

This creates:

```text
build/file_manager
```

---

## Run

```bash
./build/file_manager
```

The application starts in the current working directory.

---

## Tests

Run the unit tests:

```bash
make test
```

The tests cover core file-manager functions such as:

- directory detection
- file copy
- file move
- file delete
- directory loading

---

## Clean Build Files

```bash
make clean
```

---

## Docker Usage

Build the Docker image:

```bash
sudo docker build -t filemanager-tui .
```

Run the file manager inside the container:

```bash
sudo docker run --rm -it filemanager-tui
```

The Docker build also runs the test suite during image creation.

If Docker does not require `sudo` on your system, you can omit it.

---

## Implementation Notes

The core file-manager state is stored as an array of `FileEntry` structs.

Each entry stores:

```c
typedef struct {
    char *name;
    off_t size;
    time_t mod_time;
    int is_dir;
} FileEntry;
```

Directory loading uses `opendir`, `readdir`, and `stat`.

File copy uses low-level POSIX calls:

```text
open -> read -> write -> close
```

Move and rename use `rename`.

Delete uses `remove`.

The UI uses `ncurses` for:

- input handling
- colored file/directory display
- reverse-highlighted selection
- prompt messages
- terminal redraws

---

## Current Limitations

- copy is for regular files, not recursive directories
- no sorting yet
- no hidden-file toggle
- no permissions column
- no file preview
- no mouse support
- no scroll window for very large directories
- no protection against overwriting unless handled by the filesystem result
- paths are limited by `MAX_PATH`
- directory entries are capped by `MAX_ENTRIES`

---

## Future Improvements

- add sorting by name, size, and modified time
- add hidden-file toggle
- add recursive directory copy
- add overwrite confirmation
- add file permissions display
- add file preview pane
- add scrolling for large directories
- add better error/status panel
- add mouse support
- add CI for `make` and `make test`
- add memory-safety checks with Valgrind or sanitizers
- improve path handling for absolute and relative destinations

---


## Suggested Topics

```text
c
ncurses
terminal-ui
tui
linux
posix
file-manager
systems-programming
makefile
docker
unit-testing
```

