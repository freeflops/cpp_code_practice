#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <string.h>
#include "disk_driver.h"

static char* disk_start_addr = NULL; // 映射的首地址
static int disk_fd = -1;             // 文件描述符

char* disk_init(const char* filename) {
    // 1. 打开或创建文件
    disk_fd = open(filename, O_RDWR | O_CREAT, 0666);
    if (disk_fd < 0) {
        perror("Disk open failed");
        exit(1);
    }

    // 2. 设置文件大小 (物理扩容)
    // 如果文件是新创建的，大小为0，需要扩充到 DISK_SIZE
    struct stat st;
    fstat(disk_fd, &st);
    if (st.st_size < DISK_SIZE) {
        if (ftruncate(disk_fd, DISK_SIZE) < 0) {
            perror("Disk resize failed");
            exit(1);
        }
    }

    // 3. 建立内存映射 (核心!)
    // MAP_SHARED: 修改会同步回文件
    disk_start_addr = mmap(NULL, DISK_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, disk_fd, 0);
    
    if (disk_start_addr == MAP_FAILED) {
        perror("mmap failed");
        exit(1);
    }

    printf("[Disk Driver] Initialized. Mapped '%s' to memory.\n", filename);
    return disk_start_addr;
}

void disk_sync() {
    if (disk_start_addr) {
        msync(disk_start_addr, DISK_SIZE, MS_SYNC);
    }
}

void disk_close() {
    if (disk_start_addr) {
        munmap(disk_start_addr, DISK_SIZE);
    }
    if (disk_fd >= 0) {
        close(disk_fd);
    }
}

char* disk_get_base_addr() {
    return disk_start_addr;
}