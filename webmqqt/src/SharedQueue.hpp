#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>

struct Command {
    int id;
    std::string status;
    std::string commande;
};

// Thread-safe queue
class SharedQueue {
private:
    std::queue<Command> q;
    std::mutex mtx;
    std::condition_variable cv;

public:
    void push(const Command& cmd) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(cmd);
        }
        cv.notify_one();
    }

    Command pop() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]{ return !q.empty(); });
        Command cmd = q.front();
        q.pop();
        return cmd;
    }

    std::vector<Command> pop_all_nonblocking() {
        std::vector<Command> out;
        std::lock_guard<std::mutex> lock(mtx);
        while (!q.empty()) {
            out.push_back(q.front());
            q.pop();
        }
        return out;
    }

    void wait_for_data() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]{ return !q.empty(); });
    }
};
