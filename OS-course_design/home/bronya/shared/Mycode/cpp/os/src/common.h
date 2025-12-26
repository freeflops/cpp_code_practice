#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>

// --- 物理参数 ---
#define DISK_SIZE   (64 * 1024)  // 磁盘大小: 64KB (N=1024)
#define BLOCK_SIZE  64           // 块大小: 64B (M=64)
#define BLOCK_COUNT (DISK_SIZE / BLOCK_SIZE) // 1024个块

// --- 内存参数 ---
#define BUFFER_SIZE 8            // 内存缓冲页数 (K=8)

// --- 文件系统结构 ---
// 索引节点 (32字节)
typedef struct {
    uint32_t size;        // 文件大小
    uint16_t file_type;   // 0:目录, 1:文件
    uint16_t link_count;  // 链接数
    uint16_t blocks[12];  // 直接索引 (指向数据块号)
} Inode;

// 目录项 (16字节)
typedef struct {
    char filename[14];    // 文件名
    uint16_t inode_id;    // 对应的 Inode 编号
} DirectoryEntry;

// 超级块 (保存全局信息)
typedef struct {
    uint32_t magic_num;       // 魔数，用于校验磁盘是否已格式化
    uint32_t free_block_count;
    uint32_t free_inode_count;
    uint32_t root_inode;      // 根目录 Inode 编号
} SuperBlock;

#endif