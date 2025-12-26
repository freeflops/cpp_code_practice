#include <stdio.h>
#include <string.h>
#include "../common.h"
#include "../disk/disk_driver.h"
#include "../fs/fs.h" // 包含位图宏定义

// 外部引用
extern int bitmap_alloc(char *bitmap_start, int count);
extern void bitmap_set(char *bitmap_start, int index);

// 辅助：根据 ID 获取 Inode 在内存中的指针
// Inode 表从 Block 4 开始，每个 Block 存 2 个 Inode (因为 Block=64B, Inode=32B)
Inode* inode_get_ptr(int inode_id) {
    char *disk = disk_get_base_addr();
    // 计算该 Inode 位于磁盘的绝对偏移量
    // Inode区起点 + (id * 32字节)
    int offset = (4 * BLOCK_SIZE) + (inode_id * sizeof(Inode));
    return (Inode*)(disk + offset);
}

// 核心：分配一个新 Inode
// 返回：Inode ID (失败返回 -1)
int inode_alloc() {
    char *disk = disk_get_base_addr();
    // 读取 Inode 位图 (Block 1)
    char *imap = disk + (1 * BLOCK_SIZE);
    
    // 在 128 个 Inode 槽位中找一个空的
    int id = bitmap_alloc(imap, 128); 
    if (id == -1) {
        printf("[FS] Error: No free inodes!\n");
        return -1;
    }

    // 初始化这个 Inode
    Inode *node = inode_get_ptr(id);
    node->size = 0;
    node->file_type = 1; // 默认是普通文件
    node->link_count = 1;
    // 清空数据块索引
    for(int i=0; i<12; i++) node->blocks[i] = 0;

    printf("[FS] Allocated Inode %d\n", id);
    return id;
}