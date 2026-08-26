# fstore

`fstore` is a simple command-line file management utility created as a hands-on learning project to practice POSIX File I/O system calls covered in **Chapters 4 & 5** of *The Linux Programming Interface (TLPI)* by Michael Kerrisk.

> [!NOTE]  
> This project was built strictly for self-learning and educational exploration. It is **not** intended to be production-grade software, but rather a sandbox for exploring Linux system programming concepts.

---

## 🎯 Purpose & Learning Goals

The primary goal of this project was to move beyond standard C library functions (`fopen`, `fread`, `fwrite`) and directly interact with the Linux kernel using low-level system calls:

- **Chapter 4 (The Universal I/O Model)**: Understanding File Descriptors (FDs), opening/closing files (`open`, `close`), reading/writing byte streams (`read`, `write`), and explicitly managing file offsets (`lseek`).
- **Chapter 5 (File I/O Details)**: Exploring atomic operations, file creation flags (`O_CREAT`, `O_RDONLY`, `O_RDWR`), and file metadata/directory operations (`stat`, `unlink`, `opendir`, `readdir`).

---

## 🧠 Key Concepts & Systems Learned

1. **The Universal I/O Model**:
   - Opening files to acquire integer file descriptors representing open file descriptions in the kernel file table.
   - Performing byte transfers using `read()` and `write()` system calls.
2. **File Offsets (`lseek`)**:
   - Querying file sizes by seeking to `SEEK_END` and restoring the read position with `SEEK_SET`.
3. **Directory & Metadata Inspection**:
   - Traversing directory entry streams using `opendir()`, `readdir()`, and `closedir()`.
   - Querying file byte sizes using `stat()`.
4. **File Unlinking**:
   - Deleting files directly at the inode reference level using `unlink()`.
5. **Path & Buffer Management**:
   - Dynamically constructing target destination pathnames into the local `fstore-data/` directory.

---

## ⚙️ How the System Works

`fstore` operates as a localized file storage repository centered around the `./fstore-data/` folder:

```
fstore Project Root
 ├── fstore               # Compiled binary executable
 ├── Makefile             # Build automation script
 ├── src/
 │   └── main.c           # Source code implementing CLI commands & system calls
 └── fstore-data/         # Internal storage folder managed by fstore commands
```

When a user executes a command:
1. `main.c` validates argument counts (`argc`).
2. Command subroutines (`put`, `get`, `list`, `info`, `remove_file`, `checksum`) derive target paths using `extract_basename()` and `generate_destination_pathname()`.
3. System calls interact directly with source files and files inside `fstore-data/`.

---

## 🛠️ Build & Usage Guide

### 1. Compilation
Build the binary using the included `Makefile`:
```bash
make
```
To remove built binaries:
```bash
make clean
```

### 2. Available Commands

| Command | Syntax | Description | System Calls Used |
| :--- | :--- | :--- | :--- |
| **`put`** | `./fstore put <path/to/file>` | Copies a file from external path into `fstore-data/` | `open`, `lseek`, `read`, `write`, `close` |
| **`get`** | `./fstore get <filename>` | Copies a file from `fstore-data/` into current working directory | `open`, `lseek`, `read`, `write`, `close` |
| **`list`** | `./fstore list` | Lists all files inside `fstore-data/` along with their sizes | `opendir`, `readdir`, `stat`, `closedir` |
| **`info`** | `./fstore info <filename>` | Displays file path and byte size for a stored file | `stat` |
| **`remove_file`** | `./fstore remove_file <filename>` | Deletes a file from `fstore-data/` | `unlink` |
| **`checksum`** | `./fstore checksum <filename>` | Computes a basic additive byte checksum of a stored file | `open`, `lseek`, `read`, `close` |

---

## 🚀 Example Walkthrough

```bash
# Compile the program
make

# 1. Store a file into fstore-data/
./fstore put test.txt

# 2. List all files currently in fstore-data/
./fstore list

# 3. Get metadata for a stored file
./fstore info test.txt

# 4. Calculate byte checksum of a stored file
./fstore checksum test.txt

# 5. Retrieve file back to current directory
./fstore get test.txt

# 6. Remove file from storage
./fstore remove_file test.txt
```
