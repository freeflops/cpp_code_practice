#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "disk/disk_driver.h"
#include "memory/buffer.h"
#include "process/scheduler.h"
#include "fs/fs.h"
#include "ui/display.h"

// 引入 Shell 执行函数
// (简单起见直接声明，或者你可以建个 shell.h)
extern void shell_execute(char *cmd_str, char *result_log);
extern int fs_check_magic();
extern void fs_format();

int main() {
    printf("=== OS Simulator Kernel Started ===\n");

    // 1. 系统初始化
    char* disk = disk_init("data/disk.img");
    buffer_init();
    process_manager_init();

    // 自动检查格式化
    if (!fs_check_magic()) {
        printf("[Kernel] Disk not formatted. Auto-formatting...\n");
        fs_format();
    }

    // 初始状态导出
    ui_export_json(disk, buffer_get_status(), "Kernel Ready. Waiting for commands...");
    printf("[Kernel] Listening for commands in 'data/cmd.txt'...\n");

    // 2. 主事件循环 (Event Loop)
    char cmd_buf[128];
    char log_buf[1024];
    char final_log[2028];   // [新增] 加上时间戳后的最终日志
    
    while(1) {
        // 检查信箱是否有信 (data/cmd.txt)
        if (access("data/cmd.txt", F_OK) == 0) {
            // A. 读取命令
            FILE *fp = fopen("data/cmd.txt", "r");
            if (fp) {
                fgets(cmd_buf, sizeof(cmd_buf), fp);
                fclose(fp);
            }
            // 去除换行符 (防止显示乱码)
            cmd_buf[strcspn(cmd_buf, "\n")] = 0; 
            
            remove("data/cmd.txt");

            // B. 执行 Shell
            shell_execute(cmd_buf, log_buf);

            // C. [新增 2] 添加时间戳
            time_t now = time(NULL);
            struct tm *t = localtime(&now);
            // 格式化为: [17:30:05] 执行结果
            sprintf(final_log, "[%02d:%02d:%02d] %s", 
                    t->tm_hour, t->tm_min, t->tm_sec, log_buf);

            // D. 导出状态 (传 final_log 而不是 log_buf)
            ui_export_json(disk, buffer_get_status(), final_log);
            
            printf("[Kernel] Processed: %s -> %s\n", cmd_buf, log_buf);
        }

        // 降低 CPU 占用，每 100ms 检查一次
        usleep(100000);
    }

    disk_close();
    return 0;
}