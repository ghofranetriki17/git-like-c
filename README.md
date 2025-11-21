# Version Control System in C

## Project Description
This is a C implementation of a version control system similar to Git, developed as part of an Advanced C Programming course project. The system handles file versioning through hash-based storage and WorkTree structures.

## Features

- File Hashing: SHA256 hash calculation for file content
- Hash-based Storage: Files stored in paths derived from their content hash
- Linked List Implementation: Custom linked list for managing file data
- WorkTree Structure: Advanced data structure for managing file collections
- Snapshot System: Create and restore file snapshots
- Directory Management: List and explore directory contents
- File Operations: Copy, check existence, and manage files

## Project Structure

The main source file contains implementations of:

1. **Hash Operations**
   - hashFile(): Compute file hash and write to destination
   - sha256file(): Get file hash as string
   - hashToPath(): Convert hash to storage path

2. **Linked List Operations**
   - initList(), buildCell(), insertFirst()
   - List conversion: ltos(), stol()
   - File I/O: ltof(), ftol()
   - Search and access: listGet(), searchList()

3. **File System Operations**
   - listdir(): List directory contents
   - file_exists(): Check file existence
   - cp(): Copy files
   - blobFile(): Create file snapshots

4. **WorkTree Management**
   - WorkFile and WorkTree structures
   - createWorkFile(), appendWorkTree()
   - Serialization: wtts(), stwt()
   - File I/O: wttf(), ftwt()
   - saveWorkTree(), restoreWorkTree()

## Usage

### Basic File Operations
```c
// Create a file snapshot
blobFile("myfile.txt");

// Check if file exists
if (file_exists("myfile.txt")) {
    printf("File exists\n");
}

// Copy files
cp("destination.txt", "source.txt");
```

### List Operations
```c
List* myList = initList();
insertFirst(myList, buildCell("data1"));
insertFirst(myList, buildCell("data2"));

// Convert list to string
char* listStr = ltos(myList);
```

### WorkTree Operations
```c
WorkTree* wt = initWorkTree();
appendWorkTree(wt, "file1.txt", "hash1", 644);
appendWorkTree(wt, "file2.txt", "hash2", 755);

// Save WorkTree
saveWorkTree(wt, "saved_tree.txt");
```

## Requirements

- Windows OS (uses Windows-specific functions)
- C compiler (GCC recommended)
- Basic C standard libraries

## Compilation

```bash
gcc -o version_control main.c -lssl -lcrypto
```

## Notes

- The project uses Windows-specific functions (GetTempPath, GetTempFileName)
- For Linux compatibility, replace Windows-specific file operations with POSIX equivalents
- The SHA256 implementation uses Windows certutil command
- Memory management: Remember to free allocated memory for lists and WorkTrees

## Academic Context

This project was developed for the Advanced C Programming course at the International Institute of Technology, Sfax, under the guidance of professors Ahmed Ben Arab and Mohamed Koubaa.

## Important Functions

- `sha256file()`: Get SHA256 hash of a file
- `blobFile()`: Create instant snapshot of a file
- `saveWorkTree()`: Save entire WorkTree structure
- `restoreWorkTree()`: Restore WorkTree from saved state

The system implements core version control concepts including content-addressable storage and snapshot management.
