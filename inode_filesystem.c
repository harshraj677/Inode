/*
 * ========================================================================
 * SIMPLE INODE-BASED FILE SYSTEM SIMULATION
 * ========================================================================
 * Operating System Course Project
 * Platform: Windows OS
 * Language: C (Standard Libraries Only)
 * 
 * This program simulates an inode-based file system with:
 * - Inode structure for file metadata
 * - Direct and indirect block pointers
 * - Simulated disk using arrays
 * - Basic file operations (Create, Write, Read, Display)
 * ========================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// ========================================================================
// CONFIGURATION CONSTANTS
// ========================================================================
#define MAX_INODES 10           // Maximum number of files
#define MAX_BLOCKS 100          // Total disk blocks
#define BLOCK_SIZE 64           // Size of each block in bytes
#define DIRECT_POINTERS 4       // Number of direct block pointers
#define MAX_FILENAME 32         // Maximum filename length
#define INDIRECT_BLOCK_SIZE 10  // Number of pointers in indirect block

// ========================================================================
// DATA STRUCTURES
// ========================================================================

/*
 * INODE STRUCTURE
 * Stores metadata for each file in the file system
 */
typedef struct {
    int inode_number;                           // Unique inode identifier
    char file_name[MAX_FILENAME];               // Name of the file
    int file_size;                              // Size of file in bytes
    char file_type;                             // 'f' = regular file
    int direct_blocks[DIRECT_POINTERS];         // Direct block pointers
    int indirect_block;                         // Single indirect block pointer
    bool is_used;                               // Inode allocation status
} Inode;

/*
 * FILE SYSTEM STRUCTURE
 * Main structure managing the entire simulated disk
 */
typedef struct {
    Inode inodes[MAX_INODES];                   // Inode table
    char disk[MAX_BLOCKS][BLOCK_SIZE];          // Simulated disk blocks
    bool block_bitmap[MAX_BLOCKS];              // Block allocation bitmap
    int indirect_blocks[MAX_BLOCKS][INDIRECT_BLOCK_SIZE]; // Indirect block storage
} FileSystem;

// Global file system instance
FileSystem fs;

// ========================================================================
// FUNCTION PROTOTYPES
// ========================================================================
void initialize_filesystem();
int allocate_block();
void free_block(int block_num);
int allocate_inode();
void free_inode(int inode_num);
void create_file();
void write_file();
void read_file();
void display_inode();
void display_menu();
void display_filesystem_status();

// ========================================================================
// INITIALIZATION FUNCTIONS
// ========================================================================

/*
 * Initialize the file system
 * Sets all inodes to unused and all blocks to free
 */
void initialize_filesystem() {
    int i, j;
    
    // Initialize all inodes
    for (i = 0; i < MAX_INODES; i++) {
        fs.inodes[i].inode_number = i;
        fs.inodes[i].is_used = false;
        fs.inodes[i].file_size = 0;
        fs.inodes[i].indirect_block = -1;
        strcpy(fs.inodes[i].file_name, "");
        
        // Initialize direct block pointers to -1 (unallocated)
        for (j = 0; j < DIRECT_POINTERS; j++) {
            fs.inodes[i].direct_blocks[j] = -1;
        }
    }
    
    // Initialize block bitmap (all blocks free)
    for (i = 0; i < MAX_BLOCKS; i++) {
        fs.block_bitmap[i] = false;
        memset(fs.disk[i], 0, BLOCK_SIZE);
    }
    
    // Initialize indirect blocks
    for (i = 0; i < MAX_BLOCKS; i++) {
        for (j = 0; j < INDIRECT_BLOCK_SIZE; j++) {
            fs.indirect_blocks[i][j] = -1;
        }
    }
    
    printf("\n[SUCCESS] File system initialized successfully!\n");
    printf("- Total Inodes: %d\n", MAX_INODES);
    printf("- Total Blocks: %d\n", MAX_BLOCKS);
    printf("- Block Size: %d bytes\n", BLOCK_SIZE);
    printf("- Direct Pointers: %d\n", DIRECT_POINTERS);
}

// ========================================================================
// BLOCK ALLOCATION FUNCTIONS
// ========================================================================

/*
 * Allocate a free block from the disk
 * Returns: block number if successful, -1 if no free blocks
 */
int allocate_block() {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (!fs.block_bitmap[i]) {
            fs.block_bitmap[i] = true;  // Mark block as used
            return i;
        }
    }
    return -1;  // No free blocks available
}

/*
 * Free a previously allocated block
 */
void free_block(int block_num) {
    if (block_num >= 0 && block_num < MAX_BLOCKS) {
        fs.block_bitmap[block_num] = false;
        memset(fs.disk[block_num], 0, BLOCK_SIZE);
    }
}

// ========================================================================
// INODE ALLOCATION FUNCTIONS
// ========================================================================

/*
 * Allocate a free inode
 * Returns: inode number if successful, -1 if no free inodes
 */
int allocate_inode() {
    for (int i = 0; i < MAX_INODES; i++) {
        if (!fs.inodes[i].is_used) {
            fs.inodes[i].is_used = true;
            return i;
        }
    }
    return -1;  // No free inodes available
}

/*
 * Free a previously allocated inode and its blocks
 */
void free_inode(int inode_num) {
    if (inode_num >= 0 && inode_num < MAX_INODES) {
        Inode *inode = &fs.inodes[inode_num];
        
        // Free direct blocks
        for (int i = 0; i < DIRECT_POINTERS; i++) {
            if (inode->direct_blocks[i] != -1) {
                free_block(inode->direct_blocks[i]);
                inode->direct_blocks[i] = -1;
            }
        }
        
        // Free indirect blocks if used
        if (inode->indirect_block != -1) {
            for (int i = 0; i < INDIRECT_BLOCK_SIZE; i++) {
                int block = fs.indirect_blocks[inode->indirect_block][i];
                if (block != -1) {
                    free_block(block);
                }
            }
            free_block(inode->indirect_block);
            inode->indirect_block = -1;
        }
        
        // Reset inode
        inode->is_used = false;
        inode->file_size = 0;
        strcpy(inode->file_name, "");
    }
}

// ========================================================================
// FILE OPERATIONS
// ========================================================================

/*
 * CREATE FILE OPERATION
 * Allocates a new inode and initializes file metadata
 */
void create_file() {
    char filename[MAX_FILENAME];
    
    printf("\n========== CREATE FILE ==========\n");
    printf("Enter filename: ");
    scanf("%s", filename);
    
    // Check if file already exists
    for (int i = 0; i < MAX_INODES; i++) {
        if (fs.inodes[i].is_used && strcmp(fs.inodes[i].file_name, filename) == 0) {
            printf("[ERROR] File '%s' already exists!\n", filename);
            return;
        }
    }
    
    // Allocate a free inode
    int inode_num = allocate_inode();
    if (inode_num == -1) {
        printf("[ERROR] No free inodes available! Maximum %d files reached.\n", MAX_INODES);
        return;
    }
    
    // Initialize inode metadata
    Inode *inode = &fs.inodes[inode_num];
    strcpy(inode->file_name, filename);
    inode->file_type = 'f';  // Regular file
    inode->file_size = 0;
    
    printf("[SUCCESS] File '%s' created with inode number %d\n", filename, inode_num);
}

/*
 * WRITE FILE OPERATION
 * Writes user data to file using block allocation
 */
void write_file() {
    char filename[MAX_FILENAME];
    char data[1024];
    int inode_num = -1;
    
    printf("\n========== WRITE FILE ==========\n");
    printf("Enter filename: ");
    scanf("%s", filename);
    
    // Find the file's inode
    for (int i = 0; i < MAX_INODES; i++) {
        if (fs.inodes[i].is_used && strcmp(fs.inodes[i].file_name, filename) == 0) {
            inode_num = i;
            break;
        }
    }
    
    if (inode_num == -1) {
        printf("[ERROR] File '%s' not found!\n", filename);
        return;
    }
    
    printf("Enter data to write: ");
    getchar();  // Clear input buffer
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = 0;  // Remove newline
    
    int data_len = strlen(data);
    int blocks_needed = (data_len + BLOCK_SIZE - 1) / BLOCK_SIZE;
    
    printf("\nData length: %d bytes\n", data_len);
    printf("Blocks needed: %d\n", blocks_needed);
    
    Inode *inode = &fs.inodes[inode_num];
    int data_offset = 0;
    int blocks_allocated = 0;
    
    // Step 1: Allocate direct blocks
    for (int i = 0; i < DIRECT_POINTERS && blocks_allocated < blocks_needed; i++) {
        if (inode->direct_blocks[i] == -1) {
            int block = allocate_block();
            if (block == -1) {
                printf("[ERROR] No free blocks available!\n");
                return;
            }
            inode->direct_blocks[i] = block;
        }
        
        // Write data to block
        int write_size = (data_len - data_offset > BLOCK_SIZE) ? BLOCK_SIZE : (data_len - data_offset);
        memcpy(fs.disk[inode->direct_blocks[i]], data + data_offset, write_size);
        data_offset += write_size;
        blocks_allocated++;
        
        printf("Written to direct block %d (Block #%d)\n", i, inode->direct_blocks[i]);
    }
    
    // Step 2: Use indirect block if needed
    if (blocks_allocated < blocks_needed) {
        if (inode->indirect_block == -1) {
            inode->indirect_block = allocate_block();
            if (inode->indirect_block == -1) {
                printf("[ERROR] No free blocks for indirect pointer!\n");
                return;
            }
            printf("Allocated indirect block: %d\n", inode->indirect_block);
        }
        
        // Allocate blocks via indirect pointer
        for (int i = 0; i < INDIRECT_BLOCK_SIZE && blocks_allocated < blocks_needed; i++) {
            if (fs.indirect_blocks[inode->indirect_block][i] == -1) {
                int block = allocate_block();
                if (block == -1) {
                    printf("[ERROR] No free blocks available!\n");
                    return;
                }
                fs.indirect_blocks[inode->indirect_block][i] = block;
            }
            
            int block = fs.indirect_blocks[inode->indirect_block][i];
            int write_size = (data_len - data_offset > BLOCK_SIZE) ? BLOCK_SIZE : (data_len - data_offset);
            memcpy(fs.disk[block], data + data_offset, write_size);
            data_offset += write_size;
            blocks_allocated++;
            
            printf("Written to indirect block %d (Block #%d)\n", i, block);
        }
    }
    
    inode->file_size = data_len;
    printf("\n[SUCCESS] Written %d bytes to file '%s'\n", data_len, filename);
}

/*
 * READ FILE OPERATION
 * Reads and displays file contents from disk blocks
 */
void read_file() {
    char filename[MAX_FILENAME];
    int inode_num = -1;
    
    printf("\n========== READ FILE ==========\n");
    printf("Enter filename: ");
    scanf("%s", filename);
    
    // Find the file's inode
    for (int i = 0; i < MAX_INODES; i++) {
        if (fs.inodes[i].is_used && strcmp(fs.inodes[i].file_name, filename) == 0) {
            inode_num = i;
            break;
        }
    }
    
    if (inode_num == -1) {
        printf("[ERROR] File '%s' not found!\n", filename);
        return;
    }
    
    Inode *inode = &fs.inodes[inode_num];
    
    if (inode->file_size == 0) {
        printf("[INFO] File '%s' is empty.\n", filename);
        return;
    }
    
    printf("\n--- File Contents ---\n");
    printf("Filename: %s\n", inode->file_name);
    printf("Size: %d bytes\n", inode->file_size);
    printf("Content:\n");
    
    int bytes_read = 0;
    
    // Read from direct blocks
    for (int i = 0; i < DIRECT_POINTERS && bytes_read < inode->file_size; i++) {
        if (inode->direct_blocks[i] != -1) {
            int read_size = (inode->file_size - bytes_read > BLOCK_SIZE) ? 
                            BLOCK_SIZE : (inode->file_size - bytes_read);
            fwrite(fs.disk[inode->direct_blocks[i]], 1, read_size, stdout);
            bytes_read += read_size;
        }
    }
    
    // Read from indirect blocks
    if (inode->indirect_block != -1) {
        for (int i = 0; i < INDIRECT_BLOCK_SIZE && bytes_read < inode->file_size; i++) {
            int block = fs.indirect_blocks[inode->indirect_block][i];
            if (block != -1) {
                int read_size = (inode->file_size - bytes_read > BLOCK_SIZE) ? 
                                BLOCK_SIZE : (inode->file_size - bytes_read);
                fwrite(fs.disk[block], 1, read_size, stdout);
                bytes_read += read_size;
            }
        }
    }
    
    printf("\n--- End of File ---\n");
}

/*
 * DISPLAY INODE STRUCTURE
 * Shows detailed inode information for a specific file
 */
void display_inode() {
    char filename[MAX_FILENAME];
    int inode_num = -1;
    
    printf("\n========== DISPLAY INODE STRUCTURE ==========\n");
    printf("Enter filename: ");
    scanf("%s", filename);
    
    // Find the file's inode
    for (int i = 0; i < MAX_INODES; i++) {
        if (fs.inodes[i].is_used && strcmp(fs.inodes[i].file_name, filename) == 0) {
            inode_num = i;
            break;
        }
    }
    
    if (inode_num == -1) {
        printf("[ERROR] File '%s' not found!\n", filename);
        return;
    }
    
    Inode *inode = &fs.inodes[inode_num];
    
    printf("\n+------------------------------------------+\n");
    printf("|           INODE INFORMATION              |\n");
    printf("+------------------------------------------+\n");
    printf("| Inode Number    : %-22d |\n", inode->inode_number);
    printf("| File Name       : %-22s |\n", inode->file_name);
    printf("| File Size       : %-22d |\n", inode->file_size);
    printf("| File Type       : %-22c |\n", inode->file_type);
    printf("+------------------------------------------+\n");
    printf("| Direct Block Pointers:                   |\n");
    
    for (int i = 0; i < DIRECT_POINTERS; i++) {
        if (inode->direct_blocks[i] != -1) {
            printf("|   Direct[%d]     : Block %-15d |\n", i, inode->direct_blocks[i]);
        } else {
            printf("|   Direct[%d]     : %-22s |\n", i, "Not Allocated");
        }
    }
    
    printf("+------------------------------------------+\n");
    
    if (inode->indirect_block != -1) {
        printf("| Indirect Block  : Block %-15d |\n", inode->indirect_block);
        printf("| Indirect Pointers:                       |\n");
        for (int i = 0; i < INDIRECT_BLOCK_SIZE; i++) {
            int block = fs.indirect_blocks[inode->indirect_block][i];
            if (block != -1) {
                printf("|   Indirect[%d]   : Block %-15d |\n", i, block);
            }
        }
    } else {
        printf("| Indirect Block  : %-22s |\n", "Not Used");
    }
    
    printf("+------------------------------------------+\n");
}

/*
 * DISPLAY FILE SYSTEM STATUS
 * Shows overall file system usage statistics
 */
void display_filesystem_status() {
    int used_inodes = 0;
    int used_blocks = 0;
    
    for (int i = 0; i < MAX_INODES; i++) {
        if (fs.inodes[i].is_used) used_inodes++;
    }
    
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (fs.block_bitmap[i]) used_blocks++;
    }
    
    printf("\n========== FILE SYSTEM STATUS ==========\n");
    printf("Inodes: %d/%d used (%.1f%% full)\n", 
           used_inodes, MAX_INODES, (used_inodes * 100.0) / MAX_INODES);
    printf("Blocks: %d/%d used (%.1f%% full)\n", 
           used_blocks, MAX_BLOCKS, (used_blocks * 100.0) / MAX_BLOCKS);
    
    printf("\nExisting Files:\n");
    for (int i = 0; i < MAX_INODES; i++) {
        if (fs.inodes[i].is_used) {
            printf("  - %s (inode: %d, size: %d bytes)\n", 
                   fs.inodes[i].file_name, i, fs.inodes[i].file_size);
        }
    }
}

// ========================================================================
// MENU SYSTEM
// ========================================================================

/*
 * Display main menu
 */
void display_menu() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════╗\n");
    printf("║     INODE-BASED FILE SYSTEM SIMULATOR           ║\n");
    printf("╠══════════════════════════════════════════════════╣\n");
    printf("║  1. Create File                                  ║\n");
    printf("║  2. Write File                                   ║\n");
    printf("║  3. Read File                                    ║\n");
    printf("║  4. Display Inode Structure                      ║\n");
    printf("║  5. Display File System Status                   ║\n");
    printf("║  6. Exit                                         ║\n");
    printf("╚══════════════════════════════════════════════════╝\n");
    printf("Enter your choice: ");
}

// ========================================================================
// MAIN FUNCTION
// ========================================================================

int main() {
    int choice;
    
    // System banner
    printf("╔═══════════════════════════════════════════════════════╗\n");
    printf("║                                                       ║\n");
    printf("║      INODE-BASED FILE SYSTEM SIMULATION              ║\n");
    printf("║      Operating System Course Project                 ║\n");
    printf("║                                                       ║\n");
    printf("╚═══════════════════════════════════════════════════════╝\n");
    
    // Initialize file system
    initialize_filesystem();
    
    // Main menu loop
    while (1) {
        display_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                create_file();
                break;
            case 2:
                write_file();
                break;
            case 3:
                read_file();
                break;
            case 4:
                display_inode();
                break;
            case 5:
                display_filesystem_status();
                break;
            case 6:
                printf("\n[INFO] Exiting File System Simulator...\n");
                printf("Thank you for using the program!\n\n");
                exit(0);
            default:
                printf("\n[ERROR] Invalid choice! Please select 1-6.\n");
        }
    }
    
    return 0;
}
