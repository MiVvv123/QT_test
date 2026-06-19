#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::queue<int> data_queue;          // 共享数据队列
std::mutex mtx;                      // 互斥锁，保护队列
std::condition_variable cv;          // 条件变量，用于线程同步
const int MAX_SIZE = 5;              // 队列最大容量
bool stop_flag = false;              // 停止标志

// 生产者线程函数
void Producer() {
    int count = 0;
    while (count < 20) { // 生产20个数据后退出
        std::this_thread::sleep_for(std::chrono::milliseconds(200)); // 模拟生产耗时

        std::unique_lock<std::mutex> lock(mtx);

        // 如果队列满了，生产者就等待（释放锁，被唤醒后重新获取锁）
        cv.wait(lock, [] { return data_queue.size() < MAX_SIZE; });

        data_queue.push(count);
        std::cout << "[生产者] 生产了数据: " << count << "，当前队列大小: " << data_queue.size() << std::endl;
        count++;

        // 通知消费者可以取了
        cv.notify_one();
    }
    // 通知消费者生产完毕
    {
        std::lock_guard<std::mutex> lock(mtx);
        stop_flag = true;
    }
    cv.notify_all();
    std::cout << "[生产者] 生产结束！" << std::endl;
}

// 消费者线程函数
void Consumer() {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);

        // 如果队列为空，且生产还未结束，消费者就等待
        cv.wait(lock, [] { return !data_queue.empty() || stop_flag; });

        if (data_queue.empty() && stop_flag) {
            break; // 队列为空且生产结束，退出循环
        }

        int data = data_queue.front();
        data_queue.pop();
        std::cout << "[消费者] 消费了数据: " << data << "，当前队列大小: " << data_queue.size() << std::endl;

        // 通知生产者可以再生产了
        cv.notify_one();
    }
    std::cout << "[消费者] 消费结束！" << std::endl;
}

int main() {
    std::cout << "===== 多线程生产者-消费者模型启动 =====" << std::endl;

    // 创建生产者线程和消费者线程
    std::thread producer_thread(Producer);
    std::thread consumer_thread(Consumer);

    // 等待子线程执行完毕
    producer_thread.join();
    consumer_thread.join();

    std::cout << "===== 所有线程执行完毕 =====" << std::endl;
    return 0;
}