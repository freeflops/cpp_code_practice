#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// 进程控制块
struct PCB {
    int id;
    int priority;
    int cputime;
    int alltime;
    int startblock;
    int blocktime;
    string state; // "READY", "RUNNING", "BLOCKED", "FINISH"
    int remaining_block_time; // 阻塞倒计时
};

// 【核心修复】强力输入解析函数
// 该函数会跳过输入流中所有的非数字字符（包括 'N', '=', '.', '|', 空格换行等）
// 直到找到一个整数（支持负数）
// 这能完美解决 "N = 5." 导致的输入流错误问题
int next_int() {
    char ch;
    int result = 0;
    bool negative = false;
    bool found_digit = false;

    while (cin.get(ch)) {
        // 如果遇到负号，且后面紧跟数字（简单的预判），标记为负
        if (ch == '-') {
            negative = true;
            continue;
        }
        if (isdigit(ch)) {
            result = result * 10 + (ch - '0');
            found_digit = true;
        } else if (found_digit) {
            // 如果已经读到了数字，又遇到了非数字，说明这个数字结束了
            // 将非数字字符放回流中（以免吞掉下一个负号等），并返回结果
            // 但考虑到这题格式比较松散，简单的处理是直接返回
            break;
        } else {
            // 还没读到数字，且当前字符不是数字，重置负号标志（除非负号紧贴数字，这里简化处理）
            negative = false; 
        }
    }
    return negative ? -result : result;
}

int main() {
    // 优化IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 1. 读取进程数 N
    // 无论输入是 "5", "N=5", "N = 5." 都能正确读取
    int n = next_int();
    
    // 如果没有读到有效的 N，直接退出，防止死循环
    if (n <= 0) return 0;

    vector<PCB> procs(n);
    for (int i = 0; i < n; ++i) {
        // 使用 next_int 强力读取每一个字段
        procs[i].id = next_int();
        procs[i].priority = next_int();
        procs[i].cputime = next_int();
        procs[i].alltime = next_int();
        procs[i].startblock = next_int();
        procs[i].blocktime = next_int();
        
        procs[i].state = "READY";
        procs[i].remaining_block_time = 0;
    }

    vector<int> result_order;
    int finished_count = 0;

    // 2. 模拟主循环
    while (finished_count < n) {
        
        // --- 阶段1: 扫描当前就绪队列 ---
        int best_idx = -1;
        int max_prio = -9999999; 

        for (int i = 0; i < n; ++i) {
            if (procs[i].state == "READY") {
                if (procs[i].priority > max_prio) {
                    max_prio = procs[i].priority;
                    best_idx = i;
                }
            }
        }

        // --- 阶段2: 执行进程与时间流逝 ---
        if (best_idx != -1) {
            // A. 选中进程运行
            PCB &p = procs[best_idx];
            
            // 优先级动态调整：运行者 -3
            p.priority -= 3;
            p.cputime++;
            
            // B. 判断进程状态流转
            if (p.cputime >= p.alltime) {
                p.state = "FINISH";
                result_order.push_back(p.id);
                finished_count++;
            }
            // 只有当 startblock != -1 时才判断是否阻塞
            else if (p.startblock != -1 && p.cputime == p.startblock) {
                p.state = "BLOCKED";
                p.remaining_block_time = p.blocktime;
            }
        } else {
            // CPU 空闲 (所有未完成进程都在阻塞中)
            // 时间依然流逝，什么都不做，单纯等待阻塞倒计时更新
        }

        // --- 阶段3: 更新其他进程状态 (Aging & Wakeup) ---
        // 注意：这里模拟的是"经过了一个时间片"后的变化
        
        for (int i = 0; i < n; ++i) {
            if (procs[i].state == "FINISH") continue;

            // 1. 就绪队列老化机制
            // 题目要求：进程在就绪队列中呆一个时间片，优先数加1
            // 只有处于 READY 状态，且不是刚才运行的那个进程 (best_idx) 才加分
            if (procs[i].state == "READY" && i != best_idx) {
                procs[i].priority += 1;
            }

            // 2. 阻塞倒计时更新
            // 如果进程处于 BLOCKED 状态，倒计时减 1
            if (procs[i].state == "BLOCKED") {
                procs[i].remaining_block_time--;
                // 倒计时结束，转回 READY
                // 注意：根据题目逻辑，应该是在用完 BLOCKTIME 后转回
                if (procs[i].remaining_block_time <= 0) {
                    procs[i].state = "READY";
                }
            }
        }
    }

    // 3. 输出结果
    if (!result_order.empty()) {
        cout << result_order[0];
        for (size_t i = 1; i < result_order.size(); ++i) {
            cout << " " << result_order[i];
        }
    }
    cout << endl;

    return 0;
}