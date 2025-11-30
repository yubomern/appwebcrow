#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <iostream>

template <typename T>
class SharedQueue {
private:
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;

public:
    void push(const T &item) {
        {
            std::unique_lock<std::mutex> lock(mtx);
            q.push(item);
        }
        cv.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&] { return !q.empty(); });
        T item = q.front();
        q.pop();
        return item;
    }
};
