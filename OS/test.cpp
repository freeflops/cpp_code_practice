#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

// 定义进程状态常量
const string STATE_READY = "READY";
const string STATE_RUNNING = "RUNNING";
const string STATE_BLOCKED = "BLOCKED";
const string STATE_FINISH = "FINISH";

// 2. PCB 结构体定义
struct PCB {
    int id;             // 进程标识数 ID
    int priority;       // 进程优先数
    int cpuTime;        // 进程已占用的 CPU 时间
    int allTime;        // 进程还需占用的 CPU 时间
    int startBlock;     // 运行多少时间片后进入阻塞 (-1表示不阻塞)
    int blockTime;      // 需要阻塞的时间片长度
    int currentBlockWait; // 当前还在阻塞队列中剩余的等待时间
    string state;       // 进程状态
    PCB* next;          // 队列指针

    // 构造函数方便初始化
    PCB(int _id, int _prio, int _cpu, int _all, int _startB, int _blockT) {
        id = _id;
        priority = _prio;
        cpuTime = _cpu;
        allTime = _all;
        startBlock = _startB;
        blockTime = _blockT;
        currentBlockWait = 0;
        state = STATE_READY;
        next = nullptr;
    }
};

// 全局变量，用于存储所有进程
vector<PCB*> processes;
vector<int> finishOrder; // 存储完成顺序

// 从文件读取数据
void loadProcesses() {
    ifstream infile("input.txt");
    if (!infile) {
        cerr << "Error: Cannot open input.txt. Please ensure the file exists." << endl;
        exit(1);
    }

    int id, prio, cpu, all, startB, blockT;
    while (infile >> id >> prio >> cpu >> all >> startB >> blockT) {
        PCB* newPCB = new PCB(id, prio, cpu, all, startB, blockT);
        processes.push_back(newPCB);
    }
    infile.close();
}

// 获取就绪队列中优先级最高的进程索引
// 返回 -1 表示没有就绪进程
int getHighestPriorityIndex() {
    int maxPrio = INT_MIN;
    int selectedIndex = -1;

    for (size_t i = 0; i < processes.size(); ++i) {
        if (processes[i]->state == STATE_READY) {
            // 优先数越大，优先权越高
            if (processes[i]->priority > maxPrio) {
                maxPrio = processes[i]->priority;
                selectedIndex = i;
            }
        }
    }
    return selectedIndex;
}

void runScheduler() {
    int finishedCount = 0;
    int n = processes.size();
    PCB* runningProcess = nullptr;

    // 只要还有进程未完成，就继续循环
    while (finishedCount < n) {
        
        // 1. 阻塞队列处理：检查所有 BLOCKED 的进程
        // 进程已阻塞的进程再等待 BLOCKTIME 个时间片后，将转换成就绪状态
        for (auto p : processes) {
            if (p->state == STATE_BLOCKED) {
                p->currentBlockWait--;
                if (p->currentBlockWait <= 0) {
                    p->state = STATE_READY;
                }
            }
        }

        // 2. 调度选择策略
        // 如果当前没有运行进程（或者当前进程被阻塞/结束了），从就绪队列选一个
        if (runningProcess == nullptr) {
            int idx = getHighestPriorityIndex();
            if (idx != -1) {
                runningProcess = processes[idx];
                runningProcess->state = STATE_RUNNING;
            }
        } else {
            // 如果当前有进程在运行，由于这是动态优先级，我们需要检查是否被抢占
            // 但题目逻辑是："在就绪队列呆一个时间片+1"，"运行一个时间片-3"
            // 这种逻辑通常暗示每个时间片结束后都要重新评估
            // 为了简单起见，先把当前运行的放回就绪（如果没结束），然后重新选
            // 或者保持运行状态直到被抢占。
            // 这里采用标准的非抢占式时间片逻辑：每过一个tick，优先级变动，重新选择
            // 先把状态改回 READY (如果它还没结束且没阻塞)，让它参与下一轮竞选
            if(runningProcess->state == STATE_RUNNING) {
                 runningProcess->state = STATE_READY;
            }
            
            int idx = getHighestPriorityIndex();
            if (idx != -1) {
                runningProcess = processes[idx];
                runningProcess->state = STATE_RUNNING;
            } else {
                runningProcess = nullptr; // 只有阻塞的进程，CPU空闲
            }
        }

        // 3. 执行与优先级更新
        
        // 就绪队列老化 (对所有 READY 的进程 priority + 1)
        // 注意：当前被选为 RUNNING 的进程此时状态已经是 RUNNING，不会加 1
        for (auto p : processes) {
            if (p->state == STATE_READY) {
                p->priority += 1;
            }
        }

        // 如果有进程在运行
        if (runningProcess != nullptr) {
            // 运行逻辑
            runningProcess->priority -= 3; // 运行一个时间片，优先数减 3
            runningProcess->allTime--;
            runningProcess->cpuTime++;
            
            // 处理 StartBlock 倒计时
            if (runningProcess->startBlock > 0) {
                runningProcess->startBlock--;
            }

            // 检查是否结束
            if (runningProcess->allTime == 0) {
                runningProcess->state = STATE_FINISH;
                finishOrder.push_back(runningProcess->id);
                finishedCount++;
                runningProcess = nullptr; // 释放 CPU
            } 
            // 检查是否需要阻塞
            // 注意：题目说 STARTBLOCK 为 -1 时不阻塞，只有减到 0 时阻塞
            else if (runningProcess->startBlock == 0) {
                runningProcess->state = STATE_BLOCKED;
                runningProcess->currentBlockWait = runningProcess->blockTime;
                // 题目中的 startBlock 是一次性的还是周期性的？
                // 通常是一次性的。如果是周期性的需要重置 startBlock。
                // 根据样例 P1 startBlock=2, blockTime=3，运行2次后阻塞，之后没说再阻塞。
                // 设为 -1 防止再次阻塞
                runningProcess->startBlock = -1; 
                runningProcess = nullptr; // 释放 CPU
            }
        }
    }
}

int main() {
    // 1. 读取输入
    loadProcesses();

    // 2. 运行调度模拟
    runScheduler();

    // 3. 输出结果
    for (size_t i = 0; i < finishOrder.size(); ++i) {
        cout << finishOrder[i];
        if (i < finishOrder.size() - 1) {
            cout << " "; // 如果题目要求空格分隔
        }
    }
    

    // 清理内存
    for (auto p : processes) {
        delete p;
    }

    return 0;
}


