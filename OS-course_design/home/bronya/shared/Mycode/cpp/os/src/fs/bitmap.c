#include <stdio.h>
#include "../common.h"

// 辅助：获取某一位的状态 (0或1)
int bitmap_get(char *bitmap_start, int index) {
    int byte_offset = index / 8;
    int bit_offset = index % 8;
    // 使用位运算检查第 bit_offset 位是否为 1
    return (bitmap_start[byte_offset] & (1 << bit_offset)) ? 1 : 0;
}

// 辅助：设置某一位为 1 (占用)
void bitmap_set(char *bitmap_start, int index) {
    int byte_offset = index / 8;
    int bit_offset = index % 8;
    bitmap_start[byte_offset] |= (1 << bit_offset);
}

// 辅助：设置某一位为 0 (释放)
void bitmap_free(char *bitmap_start, int index) {
    int byte_offset = index / 8;
    int bit_offset = index % 8;
    bitmap_start[byte_offset] &= ~(1 << bit_offset);
}

// 核心：寻找并分配一个空闲位
// 返回：分配的索引号，如果没有空位返回 -1
int bitmap_alloc(char *bitmap_start, int count) {
    for (int i = 0; i < count; i++) {
        if (bitmap_get(bitmap_start, i) == 0) {
            bitmap_set(bitmap_start, i);
            return i;
        }
    }
    return -1; // 没空间了
}