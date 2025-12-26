#ifndef FS_H
#define FS_H
#include "../common.h"

// 格式化磁盘 (写入超级块、初始化位图)
void fs_format();

// 列出当前目录内容
void fs_ls(char* result );

// 创建目录
int fs_mkdir(const char* dirname);

// 创建文件
int fs_touch(const char* filename);

// 删除文件
int fs_rm(const char* filename);

// 读文件 (会调用 buffer_read)
void fs_read_file(const char* filename, char* buf);

// 写文件 (会调用 buffer_write)
int fs_write_file(const char* filename, const char* content);

#endif