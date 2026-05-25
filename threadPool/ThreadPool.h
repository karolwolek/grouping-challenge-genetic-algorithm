// ThreadPool.h

#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <vector>
#include <queue>
#include <memory>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <iostream>
#include <stdexcept>

#include "../mySmartPointer/MySmartPointer.h"
#include "../mySmartPointer/MyUniqueSmartPointer.h"

class ThreadPool {
public:
    explicit ThreadPool(std::size_t numberOfThreads = std::thread::hardware_concurrency());

    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;

    template<typename F, typename... Args>
    auto enqueue(F &&f, Args &&... args) -> std::future<std::result_of_t<F(Args...)>>;

    size_t numberOfThreads() const;

private:
    std::vector<std::thread> workers;

    std::queue<std::function<void()>> tasks;
    std::mutex queueMutex;
    std::condition_variable condition;

    bool terminate;
};

inline ThreadPool::ThreadPool(const std::size_t numberOfThreads)
    : terminate(false)
{
    for(int i = 0; i < numberOfThreads; ++i) {
        workers.emplace_back([this] {
            while(true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(queueMutex);
                    condition.wait(lock, [this] {
                        return terminate || !tasks.empty();
                    });
                    if(terminate && tasks.empty()) {
                        return;
                    }
                    task = std::move(tasks.front());
                    tasks.pop();
                }
                task();
            }
        });
    }
}

template<typename F, typename... Args>
auto ThreadPool::enqueue(F &&f, Args &&... args) -> std::future<std::result_of_t<F(Args...)>> {
    using return_type = std::result_of_t<F(Args...)>;

    const std::function<return_type()> function =
        std::bind(
            std::forward<F>(f),
            std::forward<Args>(args)...
            );

    MySmartPointer<std::packaged_task<return_type()>> task (new std::packaged_task<return_type()>(function));
    std::future<return_type> result = task->get_future();

    {
        std::unique_lock<std::mutex> lock(queueMutex);
        tasks.emplace([task]() mutable {
            (*task)();
        });
    }

    condition.notify_one();

    return result;
}

inline size_t ThreadPool::numberOfThreads() const {
    return workers.size();
}

inline ThreadPool::~ThreadPool()
{
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        terminate = true;
    }
    condition.notify_all();
    for(std::thread &worker : workers) {
        if(worker.joinable()) {
            worker.join();
        }
    }
}

#endif // THREADPOOL_H
