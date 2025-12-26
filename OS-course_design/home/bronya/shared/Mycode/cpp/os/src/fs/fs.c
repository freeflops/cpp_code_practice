#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../common.h"
#include "../disk/disk_driver.h"
#include "../memory/buffer.h"
#include "../process/scheduler.h"

// --- 布局常量 ---
#define SB_BLOCK_ID     0
#define IMAP_BLOCK_ID   1
#define BMAP_BLOCK_ID   2
#define INODE_START_BLK 4
#define DATA_START_BLK  68
#define MAGIC_NUMBER    0x20251225

// --- 全局变量：当前工作目录 ---
static int current_dir = 0; // 默认为 0 (根目录)

int fs_get_cwd() {
    return current_dir;
}

// --- 外部引用 ---
extern int inode_alloc();
extern Inode* inode_get_ptr(int inode_id);
extern int bitmap_alloc(char *bitmap_start, int count);
extern void bitmap_set(char *bitmap_start, int index);
extern int bitmap_get(char *bitmap_start, int index);
extern int dir_add_entry(int parent_id, const char *filename, int child_inode_id);
extern void buffer_write(int block_id, const char* data, int pid);
extern char* buffer_read(int block_id, int pid);
extern void bitmap_free(char *bitmap_start, int index);
extern int dir_remove_entry(int parent_id, const char *filename);
extern int dir_find_inode(int parent_id, const char *filename);

// --- 格式化 ---
void fs_format() {
    printf("[FS] Formatting disk...\n");
    char *disk = disk_get_base_addr();
    memset(disk, 0, DISK_SIZE);

    SuperBlock *sb = (SuperBlock*)(disk + SB_BLOCK_ID * BLOCK_SIZE);
    sb->magic_num = MAGIC_NUMBER;
    sb->free_block_count = BLOCK_COUNT - DATA_START_BLK - 1;
    sb->free_inode_count = 127;
    sb->root_inode = 0;

    char *bmap = disk + BMAP_BLOCK_ID * BLOCK_SIZE;
    for (int i = 0; i < DATA_START_BLK; i++) bitmap_set(bmap, i);
    bitmap_set(bmap, DATA_START_BLK); 

    char *imap = disk + IMAP_BLOCK_ID * BLOCK_SIZE;
    bitmap_set(imap, 0); 

    Inode *root = (Inode*)(disk + INODE_START_BLK * BLOCK_SIZE);
    root->file_type = 0;
    root->size = BLOCK_SIZE;
    root->link_count = 1;
    root->blocks[0] = DATA_START_BLK;

    // [关键修复] 为根目录创建 . 和 ..
    // 根目录的父目录是它自己
    dir_add_entry(0, ".", 0);
    dir_add_entry(0, "..", 0);

    current_dir = 0;
    disk_sync(); // 强制刷盘，确保格式化信息保存
    printf("[FS] Format complete.\n");
}

int fs_check_magic() {
    char *disk = disk_get_base_addr();
    SuperBlock *sb = (SuperBlock*)(disk + SB_BLOCK_ID * BLOCK_SIZE);
    return (sb->magic_num == MAGIC_NUMBER);
}

// --- fs_touch ---
int fs_touch(const char *filename) {
    os_mutex_lock();
    
    // [修复] 使用 current_dir 而不是 0
    int exist_id = dir_find_inode(current_dir, filename);
    if (exist_id != -1) {
        printf("[FS] Error: File '%s' already exists.\n", filename);
        os_mutex_unlock(); 
        return -2; 
    }

    int new_inode = inode_alloc();
    if (new_inode == -1) {
        os_mutex_unlock(); return -1; 
    }

    // [修复] 使用 current_dir 而不是 0
    if (dir_add_entry(current_dir, filename, new_inode) < 0) {
        os_mutex_unlock(); return -1;
    }
    
    printf("[FS] Created file '%s' in Dir %d\n", filename, current_dir);
    os_mutex_unlock();
    return 0;
}

// --- fs_write_file ---
int fs_write_file(const char *filename, const char *content) {
    os_mutex_lock();

    // [修复] 使用 current_dir 而不是 0
    int inode_id = dir_find_inode(current_dir, filename);
    if (inode_id == -1) {
        printf("[FS] Error: File '%s' not found.\n", filename);
        os_mutex_unlock(); return -1;
    }

    Inode *node = inode_get_ptr(inode_id);
    int len = strlen(content);
    int blocks_needed = (len + BLOCK_SIZE - 1) / BLOCK_SIZE;

    if (blocks_needed > 12) {
        os_mutex_unlock(); return -1;
    }

    printf("[FS] Writing '%s' (%d bytes)...\n", filename, len);

    char *disk = disk_get_base_addr();
    char *bmap = disk + BMAP_BLOCK_ID * BLOCK_SIZE;
    int written = 0;
    
    for (int i = 0; i < blocks_needed; i++) {
        int target_block = node->blocks[i];
        if (target_block == 0) {
            target_block = bitmap_alloc(bmap, 1024);
            if (target_block == -1) {
                os_mutex_unlock(); return -1;
            }
            node->blocks[i] = target_block;
        }

        int chunk_size = (len - written > BLOCK_SIZE) ? BLOCK_SIZE : (len - written);
        
        char temp_buf[BLOCK_SIZE];
        memset(temp_buf, 0, BLOCK_SIZE);
        memcpy(temp_buf, content + written, chunk_size);

        buffer_write(target_block, temp_buf, 0); 
        written += chunk_size;
    }

    node->size = len;
    os_mutex_unlock();
    return written;
}

// --- fs_read_file ---
void fs_read_file(const char *filename, char *buf) {
    os_mutex_lock();
    
    // [修复] 使用 current_dir 而不是 0
    int inode_id = dir_find_inode(current_dir, filename);
    if (inode_id == -1) {
        sprintf(buf, "[Error] File not found");
        os_mutex_unlock();
        return;
    }

    Inode *node = inode_get_ptr(inode_id);
    int size = node->size;
    int blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;

    int read_count = 0;
    for (int i = 0; i < blocks; i++) {
        int block_id = node->blocks[i];
        char *data = buffer_read(block_id, 0);
        int chunk = (size - read_count > BLOCK_SIZE) ? BLOCK_SIZE : (size - read_count);
        memcpy(buf + read_count, data, chunk);
        read_count += chunk;
    }
    buf[size] = '\0'; 
    os_mutex_unlock();
}

// --- fs_ls ---
void fs_ls(char *result_buf) {
    os_mutex_lock();
    
    // [修复] 获取当前目录的 Inode，而不是根目录(0)
    Inode *dir_node = inode_get_ptr(current_dir); 
    
    sprintf(result_buf, "[LS Dir:%d] ", current_dir); // 显示一下当前在哪里
    
    int count = 0;
    
    for (int i = 0; i < 12; i++) {
        int block_id = dir_node->blocks[i];
        if (block_id == 0) break; 
        
        char *data = buffer_read(block_id, 0);
        DirectoryEntry *entries = (DirectoryEntry*)data;
        
        for (int j = 0; j < 4; j++) {
            int file_inode_id = entries[j].inode_id;
            
            if (file_inode_id != 0) {
                Inode *file_node = inode_get_ptr(file_inode_id);
                char temp[64];
                // 如果是目录，加个 / 后缀
                if (file_node->file_type == 0) {
                    sprintf(temp, "%s/(DIR)  ", entries[j].filename);
                } else {
                    sprintf(temp, "%s(%dB)  ", entries[j].filename, file_node->size);
                }
                
                strcat(result_buf, temp);
                count++;
            }
        }
    }
    
    if (count == 0) {
        strcat(result_buf, "(Empty)");
    }
    
    os_mutex_unlock();
}

// --- fs_mkdir ---
int fs_mkdir(const char *dirname) {
    os_mutex_lock();

    // 1. 查重
    if (dir_find_inode(current_dir, dirname) != -1) {
        printf("[FS] Error: Directory '%s' already exists.\n", dirname);
        os_mutex_unlock(); return -2;
    }

    // 2. 分配 Inode
    int new_inode_id = inode_alloc();
    if (new_inode_id == -1) {
        os_mutex_unlock(); return -1;
    }

    // 3. 配置 Inode
    Inode *node = inode_get_ptr(new_inode_id);
    node->file_type = 0; // Directory
    node->size = BLOCK_SIZE;
    node->link_count = 1;
    
    // 4. 分配数据块
    char *disk = disk_get_base_addr();
    char *bmap = disk + BMAP_BLOCK_ID * BLOCK_SIZE;
    int new_block = bitmap_alloc(bmap, 1024);
    
    if (new_block == -1) {
        os_mutex_unlock(); return -1;
    }
    
    node->blocks[0] = new_block;
    
    // 5. 初始化新块 (清零)
    char zeros[BLOCK_SIZE];
    memset(zeros, 0, BLOCK_SIZE);
    buffer_write(new_block, zeros, 0);

    // 6. 添加到当前目录
    if (dir_add_entry(current_dir, dirname, new_inode_id) < 0) {
        os_mutex_unlock(); return -1;
    }

    // --- [核心修复] 在新目录中添加 . 和 .. ---
    // "." 指向自己 (new_inode_id)
    dir_add_entry(new_inode_id, ".", new_inode_id);
    // ".." 指向当前目录 (current_dir, 即父目录)
    dir_add_entry(new_inode_id, "..", current_dir);

    printf("[FS] Directory '%s' created (Inode %d, Parent %d)\n", dirname, new_inode_id, current_dir);
    
    disk_sync(); // 强制刷盘，防止重启丢失
    os_mutex_unlock();
    return 0;
}

// --- fs_rm ---
int fs_rm(const char *filename) {
    os_mutex_lock();

    // [修复] 使用 current_dir
    int inode_id = dir_find_inode(current_dir, filename);
    if (inode_id == -1) {
        printf("[FS] Error: File '%s' not found.\n", filename);
        os_mutex_unlock(); return -1;
    }

    Inode *node = inode_get_ptr(inode_id);
    
    char *disk = disk_get_base_addr();
    char *bmap = disk + BMAP_BLOCK_ID * BLOCK_SIZE;
    
    for (int i = 0; i < 12; i++) {
        int block_id = node->blocks[i];
        if (block_id != 0) {
            bitmap_free(bmap, block_id);
            node->blocks[i] = 0;
        }
    }

    char *imap = disk + IMAP_BLOCK_ID * BLOCK_SIZE;
    bitmap_free(imap, inode_id);
    
    // [修复] 从 current_dir 移除
    dir_remove_entry(current_dir, filename);

    printf("[FS] Removed '%s' from Dir %d\n", filename, current_dir);
    os_mutex_unlock();
    return 0;
}

// --- fs_cd ---
int fs_cd(const char *path) {
    os_mutex_lock();
    
    // 处理回到根目录
    if (strcmp(path, "/") == 0) {
        current_dir = 0;
        printf("[FS] Changed directory to Root (/)\n");
        os_mutex_unlock();
        return 0;
    }

    // 处理当前目录 (其实不做也没事，但为了逻辑完整)
    if (strcmp(path, ".") == 0) {
        os_mutex_unlock();
        return 0;
    }

    // 查找目标 (现在因为有了 .. 文件，cd .. 也能通过这里找到父目录的 Inode)
    int inode_id = dir_find_inode(current_dir, path);
    if (inode_id == -1) {
        printf("[FS] Error: Directory '%s' not found.\n", path);
        os_mutex_unlock();
        return -1;
    }

    Inode *node = inode_get_ptr(inode_id);
    if (node->file_type != 0) {
        printf("[FS] Error: '%s' is not a directory.\n", path);
        os_mutex_unlock();
        return -2;
    }

    current_dir = inode_id;
    printf("[FS] Changed directory to '%s' (Inode %d)\n", path, current_dir);
    
    os_mutex_unlock();
    return 0;
}