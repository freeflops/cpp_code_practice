#include <stdio.h>
#include <string.h>
#include "display.h"

// 将数据写入 state.json (供前端读取)
// 修改 src/ui/display.c

#define BMAP_BLOCK_ID 2 

void ui_export_json(char* disk_base, BufferPage* buffers, const char* log_msg) {
    FILE *fp = fopen("data/web/state.tmp", "w");
    if (!fp) return; // 忽略错误处理

    fprintf(fp, "{\n");

    // --- [真实] 导出磁盘位图 ---
    // 直接读取 Block 2 和 3 的位图数据
    char *bmap_ptr = disk_base + (BMAP_BLOCK_ID * BLOCK_SIZE);
    
    fprintf(fp, "  \"disk_bitmap\": [");
    for (int i = 0; i < 1024; i++) { // 遍历所有 1024 个块的状态
        int byte_offset = i / 8;
        int bit_offset = i % 8;
        
        // 从位图中读取第 i 位的状态 (0或1)
        int is_used = (bmap_ptr[byte_offset] & (1 << bit_offset)) ? 1 : 0;
        
        fprintf(fp, "%d%s", is_used, (i < 1023) ? "," : "");
    }
    fprintf(fp, "],\n");

    // ... (后面的内存和日志代码完全不用动，照抄原来的) ...
    // ...
    fprintf(fp, "  \"memory_frames\": [\n");
    if (buffers) {
        for (int i = 0; i < 8; i++) { // 假设 BUFFER_SIZE = 8
            fprintf(fp, "    {\"id\": %d, \"owner\": %d, \"dirty\": %d}%s\n", 
                    i, buffers[i].owner_pid, buffers[i].is_dirty, 
                    (i < 7) ? "," : "");
        }
    } else {
        // 空列表处理...
    }
    fprintf(fp, "  ],\n");

    fprintf(fp, "  \"last_log\": \"%s\"\n", log_msg);
    fprintf(fp, "}\n");
    
    fclose(fp);
    rename("data/web/state.tmp", "data/web/state.json");
}