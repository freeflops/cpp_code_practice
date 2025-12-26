#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "../common.h"
#include <pthread.h>

// 进程控制块 (PCB)
typedef struct {
    int pid;
    char name[32];
    int priority;      // 优先级 (数字越小优先级越高)
    int state;         // 0:Ready, 1:Running, 2:Blocked, 3:Terminated
    pthread_t thread;  // 对应的 Linux 线程句柄
} PCB;

// --- 接口定义 ---

// 初始化进程管理模块 (初始化锁)
void process_manager_init();

// 创建一个模拟进程
// name: 进程名
// priority: 优先级
// func: 进程要执行的函数
int process_create(const char* name, int priority, void* (*func)(void*));

// --- 同步机制 (Source 26) ---
// 我们用它来保护 Buffer 和 Disk，防止多线程打架
void os_mutex_lock();
void os_mutex_unlock();

// 获取当前运行的进程 ID (模拟用，通过线程ID查找)
int process_get_current_pid();

#endif