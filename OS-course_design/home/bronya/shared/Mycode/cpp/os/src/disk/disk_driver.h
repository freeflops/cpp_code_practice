#ifndef DISK_DRIVER_H
#define DISK_DRIVER_H
#include "../common.h"

// 初始化磁盘系统：打开/创建文件，建立 mmap 映射
// 返回：映射的首地址指针
char* disk_init(const char* filename);

// 将修改同步回物理文件 (msync)
void disk_sync();

// 关闭磁盘系统 (munmap)
void disk_close();

// 获取磁盘原始指针 (给 UI 模块读取位图用)
char* disk_get_base_addr();

#endif