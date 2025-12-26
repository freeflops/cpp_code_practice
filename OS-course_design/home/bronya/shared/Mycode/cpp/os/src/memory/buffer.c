#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "../common.h"
#include "../disk/disk_driver.h"
#include "../ui/display.h" 

// 全局缓冲池 (定义在 common.h 中的 K=8)
static BufferPage buffers[BUFFER_SIZE];

// 全局时钟 (用于 LRU 算法记录时间)
static long global_clock = 0;

// 初始化缓冲池
void buffer_init() {
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffers[i].frame_id = i;
        buffers[i].disk_block_id = -1; // -1 表示该页框是空的
        buffers[i].is_dirty = false;
        buffers[i].owner_pid = -1;
        buffers[i].last_access = 0;
        memset(buffers[i].data, 0, BLOCK_SIZE);
    }
    printf("[Memory] Buffer pool initialized (Size: %d frames).\n", BUFFER_SIZE);
}

// 获取缓冲池状态 (给 UI 模块用来画图)
BufferPage* buffer_get_status() {
    return buffers;
}

// 辅助函数：找到一个空闲帧，或者根据 LRU 找到需要被替换的帧
static int find_victim_page() {
    // 1. 优先找空闲页
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (buffers[i].disk_block_id == -1) {
            return i; // 找到空位，直接用
        }
    }

    // 2. 没有空位，使用 LRU 算法找 "最久未访问" 的页
    int victim = 0;
    long min_time = buffers[0].last_access;

    for (int i = 1; i < BUFFER_SIZE; i++) {
        if (buffers[i].last_access < min_time) {
            min_time = buffers[i].last_access;
            victim = i;
        }
    }
    return victim;
}

// 核心：读取盘块 (包含缺页中断处理)
char* buffer_read(int block_id, int pid) {
    global_clock++; // 时间流逝

    // 1. 查找是否命中 (In-Memory?)
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (buffers[i].disk_block_id == block_id) {
            // [HIT] 命中！
            buffers[i].last_access = global_clock; // 更新访问时间 (LRU关键)
            buffers[i].owner_pid = pid;            // 更新当前使用者
            return buffers[i].data;
        }
    }

    // 2. [MISS] 缺页，需要置换
    int victim_id = find_victim_page();
    BufferPage *victim = &buffers[victim_id];

    // 3. 如果被踢出的页是 "脏" 的 (Dirty)，必须写回磁盘
    if (victim->disk_block_id != -1 && victim->is_dirty) {
        printf("[Memory] Evicting Dirty Page %d (Disk Block %d) -> Writing back...\n", 
               victim_id, victim->disk_block_id);
        
        // 计算磁盘物理地址并写入
        char *disk_base = disk_get_base_addr();
        memcpy(disk_base + (victim->disk_block_id * BLOCK_SIZE), victim->data, BLOCK_SIZE);
        
        // 模拟写回延迟，让可视化更明显
        usleep(100000); 
    }

    // 4. 从磁盘加载新块
    char *disk_base = disk_get_base_addr();
    memcpy(victim->data, disk_base + (block_id * BLOCK_SIZE), BLOCK_SIZE);

    // 5. 更新页表信息
    victim->disk_block_id = block_id;
    victim->owner_pid = pid;
    victim->last_access = global_clock;
    victim->is_dirty = false; // 新载入的页是干净的

    return victim->data;
}

// 核心：写入盘块
void buffer_write(int block_id, const char* data, int pid) {
    // 1. 先读进来 (确保在内存中)
    char *page_ptr = buffer_read(block_id, pid);
    
    // 2. 找到对应的页框结构体
    // (因为 buffer_read 只返回数据指针，这里为了改状态需要重找一下 index，或者优化 buffer_read)
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (buffers[i].data == page_ptr) {
            // 3. 写入数据
            memcpy(buffers[i].data, data, BLOCK_SIZE);
            // 4. 标记为脏 (Dirty)
            buffers[i].is_dirty = true; 
            printf("[Memory] Process %d wrote to Block %d (Marked DIRTY)\n", pid, block_id);
            break;
        }
    }
}

// 强制刷新所有脏页 (通常在关机或 sync 时调用)
void buffer_flush_all() {
    char *disk_base = disk_get_base_addr();
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (buffers[i].disk_block_id != -1 && buffers[i].is_dirty) {
            memcpy(disk_base + (buffers[i].disk_block_id * BLOCK_SIZE), buffers[i].data, BLOCK_SIZE);
            buffers[i].is_dirty = false;
        }
    }
}