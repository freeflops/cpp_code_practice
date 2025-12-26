#include <stdio.h>
#include <string.h>
#include "../common.h"
#include "../memory/buffer.h"
#include "../disk/disk_driver.h" // 需要获取磁盘基地址来操作位图

// 外部引用
extern Inode* inode_get_ptr(int inode_id);
extern int bitmap_alloc(char *bitmap_start, int count);
extern void bitmap_set(char *bitmap_start, int index);

// 核心：在目录中增加一个文件记录 (支持多块扩容版)
int dir_add_entry(int parent_id, const char *filename, int child_inode_id) {
    Inode *parent = inode_get_ptr(parent_id);
    
    // 准备位图指针 (为了在目录满时分配新块)
    char *disk = disk_get_base_addr();
    // 假设 Block Bitmap 在 Block 2 (根据 fs.c 的定义)
    #define BMAP_BLOCK_ID 2 
    char *bmap = disk + BMAP_BLOCK_ID * BLOCK_SIZE;

    // 遍历 Inode 的 12 个直接数据块索引
    for (int i = 0; i < 12; i++) {
        int block_id = parent->blocks[i];

        // 情况 A: 这个块索引还没分配 (比如 blocks[1] 是 0)
        // 这意味着前面的块都满了，我们需要给目录分配一个新块来存更多文件
        if (block_id == 0) {
            int new_block = bitmap_alloc(bmap, 1024);
            if (new_block == -1) {
                printf("[FS] Error: Disk is full, cannot extend directory!\n");
                return -1;
            }
            // 1. 更新 Inode
            parent->blocks[i] = new_block;
            parent->size += BLOCK_SIZE; // 目录变大了
            
            // 2. 初始化新块 (清零)
            // 必须清零，否则里面可能是乱码，被当成文件名
            char zeros[BLOCK_SIZE];
            memset(zeros, 0, BLOCK_SIZE);
            buffer_write(new_block, zeros, 0);

            printf("[FS] Directory extended: Allocated new Block %d\n", new_block);
            
            // 将 block_id 指向这个新块，继续后面的逻辑
            block_id = new_block;
        }

        // 情况 B: 块已存在，读取它并在里面找空位
        char *buf = buffer_read(block_id, 0);
        DirectoryEntry *entries = (DirectoryEntry*)buf;

        // 一个块 64 字节，每项 16 字节 -> 4 项
        for (int j = 0; j < 4; j++) {
            if (entries[j].inode_id == 0) { // 找到空位 (0表示空闲)
                // 写入数据
                strncpy(entries[j].filename, filename, 13);
                entries[j].inode_id = child_inode_id;
                
                // 标记脏页写回
                buffer_write(block_id, buf, 0);
                
                printf("[FS] Directory: Added '%s' (Inode %d) to Dir %d [Block %d, Slot %d]\n", 
                       filename, child_inode_id, parent_id, block_id, j);
                return 0; // 成功返回
            }
        }
        // 如果这个块里的 4 个位置都满了，循环会继续，进入 i+1 个块
    }

    printf("[FS] Error: Directory is full (Limit 12*4 = 48 files)\n");
    return -1;
}

// 查找文件 (也顺便升级一下支持多块查找)
int dir_find_inode(int parent_id, const char *filename) {
    Inode *parent = inode_get_ptr(parent_id);
    
    for (int i = 0; i < 12; i++) {
        int block_id = parent->blocks[i];
        if (block_id == 0) break;

        // 读入目录块
        char *buf = buffer_read(block_id, 0);
        DirectoryEntry *entries = (DirectoryEntry*)buf;

        // [调试] 打印当前扫描到的文件
        // printf("[Dir Debug] Scanning Block %d...\n", block_id);
        
        for (int j = 0; j < 4; j++) {
            // 只打印有效条目
            if (entries[j].inode_id != 0) {
                // printf("  Slot %d: '%s' (Inode %d)\n", j, entries[j].filename, entries[j].inode_id);
                
                // 比较文件名
                if (strcmp(entries[j].filename, filename) == 0) {
                    return entries[j].inode_id; // 找到了！
                }
            }
        }
    }
    return -1; // 没找到
}

// [新增] 从目录中删除条目
int dir_remove_entry(int parent_id, const char *filename) {
    Inode *parent = inode_get_ptr(parent_id);
    
    for (int i = 0; i < 12; i++) {
        int block_id = parent->blocks[i];
        if (block_id == 0) break;

        char *buf = buffer_read(block_id, 0);
        DirectoryEntry *entries = (DirectoryEntry*)buf;

        for (int j = 0; j < 4; j++) {
            if (entries[j].inode_id != 0 && strcmp(entries[j].filename, filename) == 0) {
                // 找到了！直接清零
                memset(&entries[j], 0, sizeof(DirectoryEntry));
                // 标记脏页写回
                buffer_write(block_id, buf, 0);
                printf("[FS] Directory: Removed '%s' from Dir %d\n", filename, parent_id);
                return 0;
            }
        }
    }
    return -1; // 没找到
}