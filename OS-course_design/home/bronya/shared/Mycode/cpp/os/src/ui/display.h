#ifndef DISPLAY_H
#define DISPLAY_H
#include "../common.h"
#include "../memory/buffer.h"

// 导出当前系统状态为 JSON 文件
// 参数：磁盘基地址 (用于读位图)，缓冲池数组，自定义日志信息
void ui_export_json(char* disk_base, BufferPage* buffers, const char* log_msg);

#endif