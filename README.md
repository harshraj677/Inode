# 📂 Inode-Based File System Simulation

## 🎯 Project Overview

This is a **simple inode-based file system simulator** written in C that demonstrates core Operating System concepts including:

- ✅ Inode structure for file metadata management
- ✅ Direct and indirect block pointers
- ✅ Simulated disk using arrays
- ✅ Block allocation using bitmap
- ✅ Basic file operations (Create, Write, Read, Display)

---

## 🔧 System Requirements

- **Operating System:** Windows
- **Compiler:** GCC / MinGW / Dev-C++ / Microsoft Visual C++
- **Language:** C (Standard Libraries Only)

---

## 📋 File System Specifications

| Parameter | Value |
|-----------|-------|
| Maximum Inodes | 10 |
| Total Disk Blocks | 100 |
| Block Size | 64 bytes |
| Direct Pointers | 4 |
| Indirect Block Capacity | 10 pointers |
| Maximum Filename Length | 32 characters |

---

## 🚀 Compilation Instructions

### Method 1: Using GCC/MinGW (Recommended)

```bash
gcc inode_filesystem.c -o inode_filesystem.exe
```

### Method 2: Using Dev-C++

1. Open Dev-C++
2. File → New → Source File
3. Copy the code from `inode_filesystem.c`
4. Save the file
5. Execute → Compile & Run (F11)

### Method 3: Using Visual Studio Code

```bash
gcc -Wall -Wextra inode_filesystem.c -o inode_filesystem.exe
```

### Method 4: Using Microsoft Visual C++ Compiler

```bash
cl inode_filesystem.c
```

---

## ▶️ Running the Program

After compilation, run the executable:

```bash
./inode_filesystem.exe
```

Or simply double-click `inode_filesystem.exe` in Windows Explorer.

---

## 📖 Usage Guide

### Main Menu Options

```
╔══════════════════════════════════════════════════╗
║     INODE-BASED FILE SYSTEM SIMULATOR           ║
╠══════════════════════════════════════════════════╣
║  1. Create File                                  ║
║  2. Write File                                   ║
║  3. Read File                                    ║
║  4. Display Inode Structure                      ║
║  5. Display File System Status                   ║
║  6. Exit                                         ║
╚══════════════════════════════════════════════════╝
```

---

## 💡 Sample Usage Workflow

### Example 1: Create and Write a Small File

**Steps:**
1. Select **1** → Create File
2. Enter filename: `test.txt`
3. Select **2** → Write File
4. Enter filename: `test.txt`
5. Enter data: `Hello World`
6. Select **4** → Display Inode Structure
7. Enter filename: `test.txt`

**Expected Output:**
```
[SUCCESS] File 'test.txt' created with inode number 0
Data length: 11 bytes
Blocks needed: 1
Written to direct block 0 (Block #0)
[SUCCESS] Written 11 bytes to file 'test.txt'
```

---

### Example 2: Write Large File (Using Indirect Blocks)

**Steps:**
1. Create file: `large.txt`
2. Write data longer than 256 bytes (4 direct blocks × 64 bytes)

**Expected Behavior:**
- First 4 blocks use **direct pointers**
- Additional blocks use **indirect block pointer**

**Sample Output:**
```
Written to direct block 0 (Block #0)
Written to direct block 1 (Block #1)
Written to direct block 2 (Block #2)
Written to direct block 3 (Block #3)
Allocated indirect block: 4
Written to indirect block 0 (Block #5)
Written to indirect block 1 (Block #6)
```

---

### Example 3: Display Inode Structure

**Output Format:**
```
+------------------------------------------+
|           INODE INFORMATION              |
+------------------------------------------+
| Inode Number    : 0                      |
| File Name       : test.txt               |
| File Size       : 11                     |
| File Type       : f                      |
+------------------------------------------+
| Direct Block Pointers:                   |
|   Direct[0]     : Block 0                |
|   Direct[1]     : Not Allocated          |
|   Direct[2]     : Not Allocated          |
|   Direct[3]     : Not Allocated          |
+------------------------------------------+
| Indirect Block  : Not Used               |
+------------------------------------------+
```

---

## 🧠 Key Concepts Demonstrated

### 1. Inode Structure
Each file has an inode containing:
- Inode number (unique identifier)
- File name
- File size
- File type
- Direct block pointers (4)
- Single indirect block pointer
- Usage status

### 2. Block Allocation
- **Direct Pointers:** Store first 4 block addresses directly
- **Indirect Pointer:** Points to a block containing more block addresses
- **Maximum File Size:** (4 direct + 10 indirect) × 64 bytes = 896 bytes

### 3. Bitmap Allocation
- Boolean array tracks free/used blocks
- `true` = block allocated
- `false` = block free

---

## 🎓 For Viva/Presentation

### Common Questions & Answers

**Q1: Is this a real file system?**
> No, this is a **simulation** to understand inode-based file management concepts used in real Unix/Linux file systems.

**Q2: What are direct and indirect blocks?**
> **Direct blocks** store file data addresses directly in inode. **Indirect blocks** store addresses of additional data blocks, allowing larger files.

**Q3: Why use inodes?**
> Inodes separate file metadata from file names, enabling:
> - Multiple names (hard links) for one file
> - Efficient file system operations
> - Better organization of file attributes

**Q4: What is the maximum file size in this system?**
> (4 direct blocks + 10 indirect blocks) × 64 bytes = **896 bytes maximum**

**Q5: Can this handle multiple users?**
> This is a single-user simulation. Real systems add permission bits and ownership fields to inodes.

---

## 📊 Project Structure

```
inode/
│
├── inode_filesystem.c     # Main source code
├── README.md              # This file
└── SAMPLE_OUTPUT.txt      # Sample execution output
```

---

## ⚠️ Limitations

1. **Not persistent** - data lost after program exits
2. **No deletion** - no file delete operation (can be added)
3. **Fixed sizes** - block size and counts are constants
4. **No directories** - flat file structure only
5. **Simple allocation** - first-fit block allocation

---

## 🔬 Possible Extensions

- [ ] Add file deletion operation
- [ ] Implement directory support
- [ ] Add file permissions
- [ ] Persistent storage (save to disk file)
- [ ] Support for hard/soft links
- [ ] Better allocation strategies (best-fit, worst-fit)

---

## 👨‍💻 Author Information

**Project:** Inode-Based File System Simulation  
**Course:** Operating Systems  
**Platform:** Windows OS  
**Language:** C (Standard Libraries)  
**Date:** December 2025

---

## 📝 License

This is an educational project for Operating Systems course demonstration.

---

## 🆘 Troubleshooting

### Issue: Program crashes on input
**Solution:** Ensure filename doesn't exceed 31 characters

### Issue: "No free blocks available"
**Solution:** Maximum 100 blocks available. Delete files or restart program.

### Issue: Compilation errors
**Solution:** Ensure you have GCC/MinGW installed and in PATH

---

## 📧 Support

For questions or issues, refer to:
- Course instructor
- Operating Systems textbook (Chapter: File Systems)
- Unix/Linux filesystem documentation

---

**Happy Learning! 🎉**
