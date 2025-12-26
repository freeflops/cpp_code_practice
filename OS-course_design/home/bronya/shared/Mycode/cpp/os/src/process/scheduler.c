#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "scheduler.h"

#define MAX_PROCESSES 10

// 全局进程表
static PCB process_table[MAX_PROCESSES];
static int process_count = 0;

// 全局大锁 (保护文件系统)
static pthread_mutex_t fs_mutex;

void process_manager_init() {
    pthread_mutex_init(&fs_mutex, NULL);
    memset(process_table, 0, sizeof(process_table));
    // 创建一个 PID 0 代表内核/主线程
    process_table[0].pid = 0;
    strcpy(process_table[0].name, "KERNEL");
    process_table[0].state = 1; // Running
    process_table[0].thread = pthread_self();
    process_count = 1;
    printf("[Process] Manager Initialized. Global FS Lock ready.\n");
}

// 封装锁操作
void os_mutex_lock() {
    pthread_mutex_lock(&fs_mutex);
}

void os_mutex_unlock() {
    pthread_mutex_unlock(&fs_mutex);
}

// 辅助：根据线程ID找PID
int process_get_current_pid() {
    pthread_t self = pthread_self();
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (pthread_equal(process_table[i].thread, self)) {
            return process_table[i].pid;
        }
    }
    return 0; // 找不到默认算内核
}

// 线程包装器：为了在线程启动前打印日志
static void* thread_wrapper(void* arg) {
    int slot = *(int*)arg;
    free(arg); // 释放参数内存

    PCB *pcb = &process_table[slot];
    pcb->state = 1; // Running
    printf("[Process] PID %d (%s) Started. Priority: %d\n", pcb->pid, pcb->name, pcb->priority);

    // 等待一下，模拟调度延时
    sleep(1); 

    // 执行真正的任务函数，注意：任务函数内部需要自己加锁！
    // 或者我们规定：凡是调用 fs_xxx 都会自动加锁（我们在底层加）
    return NULL; 
}

// 创建进程
int process_create(const char* name, int priority, void* (*func)(void*)) {
    if (process_count >= MAX_PROCESSES) {
        printf("[Process] Error: Max processes limit reached.\n");
        return -1;
    }

    // 1. 分配 PCB
    int slot = process_count++; // 简单分配
    process_table[slot].pid = 100 + slot; // PID 从 100 开始
    strcpy(process_table[slot].name, name);
    process_table[slot].priority = priority;
    process_table[slot].state = 0; // Ready

    // 2. 传递 slot 给线程
    int *arg = malloc(sizeof(int));
    *arg = slot;

    // 3. 创建线程 (Source 23: 采用编程语言提供的线程机制)
    if (pthread_create(&process_table[slot].thread, NULL, func, arg) != 0) {
        printf("[Process] Failed to create thread.\n");
        return -1;
    }

    return process_table[slot].pid;
}