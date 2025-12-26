#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fs/fs.h"
#include "common.h"

// --- 外部引用声明 (与 fs.c 保持一致) ---
extern void fs_format();
extern int fs_touch(const char* filename);
extern int fs_write_file(const char* filename, const char* content);
extern void fs_read_file(const char* filename, char* buf);
extern int fs_mkdir(const char *dirname);
extern int fs_rm(const char *filename);
extern void fs_ls(char *result_buf);     // 确保参数是 char*
extern int fs_cd(const char *path);      // [新增]
extern int fs_get_cwd();                 // [新增]

void shell_execute(char *cmd_str, char *result_log) {
    cmd_str[strcspn(cmd_str, "\n")] = 0; // 去除换行
    printf("[Shell] Executing: '%s'\n", cmd_str);

    char *cmd = strtok(cmd_str, " ");
    if (!cmd) return;

    // --- 1. Format ---
    if (strcmp(cmd, "format") == 0) {
        fs_format();
        sprintf(result_log, "Disk formatted successfully.");
    }
    // --- 2. Touch (创建) ---
    else if (strcmp(cmd, "touch") == 0) {
        char *arg1 = strtok(NULL, " ");interpreter --model gemini/gemini-pro
        if (arg1) {
            int ret = fs_touch(arg1);
            if (ret == 0)
                sprintf(result_log, "Created file: %s", arg1);
            else if (ret == -2)     
                sprintf(result_log, "[Error] File '%s' already exists!", arg1); 
            else
                sprintf(result_log, "[Error] Failed to create '%s' (Disk Full?)", arg1);
        } else {
            sprintf(result_log, "[Error] Usage: touch <filename>");
        }
    }
    // --- 3. Write (写入) ---
    else if (strcmp(cmd, "write") == 0) {
        char *filename = strtok(NULL, " ");
        char *content = strtok(NULL, ""); 
        if (filename && content) {
            int bytes = fs_write_file(filename, content);
            if (bytes > 0)
                sprintf(result_log, "Wrote %d bytes to %s", bytes, filename);
            else
                sprintf(result_log, "[Error] Write failed (File not found or Disk full)");
        } else {
            sprintf(result_log, "[Error] Usage: write <filename> <content>");
        }
    }
    // --- 4. Cat (读取) ---
    else if (strcmp(cmd, "cat") == 0) {
        char *arg1 = strtok(NULL, " ");
        if (arg1) {
            char buf[1024]; 
            memset(buf, 0, 1024);
            
            // fs_read_file 现在会将 [Error] 写入 buf，或者写入文件内容
            fs_read_file(arg1, buf);
            
            // 如果读到的内容是以 [Error] 开头，直接显示错误，不加 CAT 前缀
            if (strncmp(buf, "[Error]", 7) == 0) {
                sprintf(result_log, "%s", buf);
            } else if (strlen(buf) > 0) {
                sprintf(result_log, "[CAT %s] %s", arg1, buf);
            } else {
                sprintf(result_log, "File empty.");
            }
        } else {
            sprintf(result_log, "[Error] Usage: cat <filename>");
        }
    }
    // --- 5. ls ---
    else if (strcmp(cmd, "ls") == 0) {
        // 调用 fs_ls 把结果写入 result_log
        fs_ls(result_log);
    }
    // --- 6. mkdir ---
    else if (strcmp(cmd, "mkdir") == 0) {
        char *arg1 = strtok(NULL, " ");
        if (arg1) {
            int ret = fs_mkdir(arg1);
            if (ret == 0) sprintf(result_log, "Directory created: %s", arg1);
            else if (ret == -2) sprintf(result_log, "[Error] Directory '%s' already exists", arg1);
            else sprintf(result_log, "[Error] Failed to create directory");
        } else {
            sprintf(result_log, "[Error] Usage: mkdir <dirname>");
        }
    }
    // --- 7. rm ---
    else if (strcmp(cmd, "rm") == 0) {
        char *arg1 = strtok(NULL, " ");
        if (arg1) {
            int ret = fs_rm(arg1);
            if (ret == 0) sprintf(result_log, "Removed: %s", arg1);
            else sprintf(result_log, "[Error] Failed to remove '%s' (Not found)", arg1);
        } else {
            sprintf(result_log, "[Error] Usage: rm <filename>");
        }
    }
    // --- 8. cd (新增) ---
    else if (strcmp(cmd, "cd") == 0) {
        char *arg1 = strtok(NULL, " ");
        if (arg1) {
            // cd <dirname>
            int ret = fs_cd(arg1);
            if (ret == 0) {
                sprintf(result_log, "Changed dir to: %s (Inode %d)", arg1, fs_get_cwd());
            } 
            else if (ret == -2) {
                sprintf(result_log, "[Error] '%s' is not a directory", arg1);
            } 
            else {
                sprintf(result_log, "[Error] Directory '%s' not found", arg1);
            }
        } else {
            // cd (无参数) -> 回到根目录
            fs_cd("/");
            sprintf(result_log, "Back to Root (/)");
        }
    }

    // --- 未知命令 ---
    else {
        sprintf(result_log, "[Error] Unknown command: %s", cmd);
    }
}