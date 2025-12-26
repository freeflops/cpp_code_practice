#ifndef BUFFER_H
#define BUFFER_H
#include "../common.h"

// 缓冲控制块
typedef struct {
    int frame_id;       // 物理页框号 (0-7)
    int disk_block_id;  // 映射的磁盘块号 (-1表示空)
    bool is_dirty;      // 是否被修改
    int owner_pid;      // 占用该页的进程ID
    long last_access;   // 上次访问时间 (用于LRU)
    char data[BLOCK_SIZE]; // 实际数据缓存
} BufferPage;

void buffer_init();

// 核心接口：请求读取某个磁盘块
// 逻辑：如果块在内存 -> 返回指针; 如果不在 -> LRU置换 -> 读盘 -> 返回指针
char* buffer_read(int block_id, int pid);

// 核心接口：请求写入 (标记为 dirty)
// 逻辑：写入缓存，标记 dirty=true，暂时不写回磁盘
void buffer_write(int block_id, const char* data, int pid);

// 强制刷新所有脏页回磁盘
void buffer_flush_all();

// 获取缓冲池状态 (给 UI 模块用)
BufferPage* buffer_get_status();

#endif