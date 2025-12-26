# 🖥️ OS Simulator - Web-Based Operating System Kernel

> **基于 Web 可视化的操作系统课程设计** > 一个模拟了文件系统、内存缓冲、进程并发控制的微型操作系统内核。

## 📖 项目简介 (Introduction)

本项目是一个运行在 Linux 环境下的操作系统模拟器。它并非简单的算法演示，而是实现了一个具有**持久化存储能力**的完整内核原型。

最大的特色采用了 **前后端分离架构**：

* **前端 (Web UI)**：基于 Vue.js 实现的交互式终端，实时展示磁盘位图 (Bitmap)、内存缓冲区 (Buffer Cache) 和系统日志。
* **中间件 (Python)**：充当桥梁，通过文件信箱机制实现 Web 与 C 内核的异步通信。
* **后端 (C Kernel)**：核心逻辑，实现了 Inode 文件系统、LRU 内存置换算法和多进程锁机制。

## ✨ 核心特性 (Features)

### 1. 📂 完备的文件系统 (File System)

* **Unix 风格设计**：基于 Inode 和 SuperBlock 的经典架构。
* **目录树支持**：支持多级目录创建，支持 `cd` 进入子目录，支持 `cd ..` 返回上级，支持 `cd /` 回根目录。
* **持久化存储**：所有数据写入 `disk.img` 镜像文件，**重启内核数据不丢失**。
* **大文件支持**：支持跨盘块 (Multi-block) 的文件读写。
* **空间管理**：基于位示图 (Bitmap) 的磁盘空间分配与回收。

### 2. 🚀 内存管理 (Memory Management)

* **Buffer Cache**：实现了高速缓冲池，减少磁盘 I/O。
* **LRU 算法**：采用“最近最少使用”算法自动淘汰页框。
* **写回策略**：支持 Dirty Page 标记，仅在置换或 Sync 时写回磁盘。

### 3. 🔒 进程与并发 (Concurrency)

* **原子操作**：核心文件操作 (`write`, `mkdir` 等) 加锁保护。
* **死锁预防**：健壮的错误处理机制，防止因异常导致的死锁。

### 4. 💻 交互式 Shell

* 支持类似 Linux 的常用命令 (`ls`, `touch`, `mkdir`, `rm`, `cat`, `write` 等)。
* 提供错误弹窗提示与详细的系统运行日志。

---

## 🛠️ 项目结构 (Structure)

```text
OS-Simulator/
├── src/
│   ├── main.c           # 内核入口与主循环
│   ├── shell.c          # 命令解析器
│   ├── common.h         # 全局常量与配置
│   ├── disk/            # 磁盘驱动 (mmap实现)
│   ├── fs/              # 文件系统核心 (inode, bitmap, directory)
│   ├── memory/          # 内存缓冲池 (LRU Buffer)
│   ├── process/         # 进程调度与锁
│   └── ui/              # JSON 状态导出模块
├── data/
│   ├── disk.img         # 虚拟磁盘镜像 (自动生成)
│   ├── cmd.txt          # 命令信箱 (Web -> Kernel)
│   ├── state.json       # 系统状态 (Kernel -> Web)
│   └── web/             # 前端静态资源 (HTML/Vue)
└── server.py            # Python HTTP 通信桥接器

```

---

## 🚀 快速开始 (Quick Start)

### 1. 环境依赖

* **OS**: Linux (推荐 Manjaro/Ubuntu) 或 WSL2。
* **Compiler**: GCC。
* **Runtime**: Python 3.x (用于 Web 服务)。

### 2. 编译内核

在项目根目录下运行编译命令（或使用 VS Code 的 Build Task）：

```bash
mkdir -p build/debug
gcc -g src/*.c src/disk/*.c src/ui/*.c src/memory/*.c src/fs/*.c src/process/*.c \
    -o build/debug/main -Isrc -lpthread

```

### 3. 启动系统 (双终端模式)

你需要同时打开两个终端窗口。

**终端 1：启动 Web 服务器**

```bash
python3 server.py
# 输出: Serving at http://localhost:8000

```

**终端 2：启动 OS 内核**

```bash
./build/debug/main
# 输出: === OS Simulator Kernel Started ===

```

### 4. 访问界面

打开浏览器访问：[http://localhost:8000](https://www.google.com/search?q=http://localhost:8000)

---

## ⌨️ 命令手册 (Command Manual)

在 Web 界面的终端输入框中，支持以下命令：

| 命令 | 格式 | 说明 | 示例 |
| --- | --- | --- | --- |
| **format** | `format` | **格式化磁盘** (慎用，会清空数据) | `format` |
| **ls** | `ls` | 列出当前目录下的文件和文件夹 | `ls` |
| **mkdir** | `mkdir <name>` | 创建新目录 | `mkdir photos` |
| **cd** | `cd <path>` | 切换目录 (支持 `..` 和 `/`) | `cd photos`, `cd ..` |
| **touch** | `touch <name>` | 创建空文件 | `touch notes.txt` |
| **rm** | `rm <name>` | 删除文件或空目录 (回收空间) | `rm notes.txt` |
| **write** | `write <name> <content>` | 向文件写入内容 (覆盖) | `write a.txt hello_world` |
| **cat** | `cat <name>` | 读取并显示文件内容 | `cat a.txt` |

---

## 📸 运行截图 (Screenshots)

*(此处你可以放一张你运行界面的截图，显示磁盘红绿格子和终端日志)*

---

## ⚠️ 常见问题 (FAQ)

**Q: 为什么重启后文件还在？**
A: 内核实现了持久化存储。所有操作都会通过 `disk_sync()` 实时写入 `data/disk.img` 文件。

**Q: 为什么 Web 界面没反应？**
A: 请确保 `server.py` 和 `./build/debug/main` 两个进程都在运行。Web 发送命令给 Python，Python 写文件，C 内核读文件执行。

**Q: 磁盘图中的红色块是什么？**
A: 红色代表被占用的磁盘块 (Used Block)，绿色代表空闲 (Free)。前 68 个块通常是红色的，因为它们存储了超级块、位图和 Inode 表等系统元数据。

---

### Author

Developed by **zaychyk** for OS Course Design.