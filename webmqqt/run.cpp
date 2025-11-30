// run.cpp
// Builds with: g++ -std=c++17 run.cpp -pthread -o run
// Usage: ./run
// It reads conf.txt to get host/port but mainly just runs local ./main_qtt processes.

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

// helper to spawn a process (non-blocking). argv must be null-terminated.
pid_t spawn_proc(char *const argv[]) {
    pid_t pid = fork();
    if (pid == 0) {
        // child
        // setpgid to decouple from parent's terminal/session
        setpgid(0, 0);
        execv(argv[0], argv);
        // if execv returns, error
        perror("execv");
        _exit(127);
    }
    return pid;
}

int main() {
    // 1) Start broker
    {
        char *args[] = { (char*)"./main_qtt", (char*)"broker", nullptr };
        pid_t p = spawn_proc(args);
        cout << "[run] started broker pid=" << p << "\n";
        // give it a moment to bind
        this_thread::sleep_for(chrono::milliseconds(400));
    }

    // 2) Launch receivers (e.g., 2 receivers)
    vector<pid_t> pids;
    for (int i = 1; i <= 2; ++i) {
        string name = "recv" + to_string(i);
        // ./main_qtt receiver recv1 topic1 20
        char *args[] = { (char*)"./main_qtt", (char*)"receiver", (char*)name.c_str(), (char*)"topic1", (char*)"20", nullptr };
        // execv requires persistent pointers; allocate argv on heap
        vector<char*> argv;
        argv.push_back(strdup("./main_qtt"));
        argv.push_back(strdup("receiver"));
        argv.push_back(strdup(name.c_str()));
        argv.push_back(strdup("topic1"));
        argv.push_back(strdup("20"));
        argv.push_back(nullptr);

        pid_t pid = fork();
        if (pid == 0) {
            setpgid(0,0);
            execv(argv[0], argv.data());
            perror("execv");
            _exit(127);
        } else if (pid > 0) {
            pids.push_back(pid);
            cout << "[run] started receiver " << name << " pid=" << pid << "\n";
        }
        // free strdup'd strings in parent
        for (auto s : argv) if (s) free(s);
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    // 3) Launch senders (e.g., 2 senders)
    for (int i = 1; i <= 2; ++i) {
        string name = "send" + to_string(i);
        // ./main_qtt sender send1 topic1 50 100
        vector<char*> argv;
        argv.push_back(strdup("./main_qtt"));
        argv.push_back(strdup("sender"));
        argv.push_back(strdup(name.c_str()));
        argv.push_back(strdup("topic1"));
        argv.push_back(strdup("50"));   // messages
        argv.push_back(strdup("100"));  // ms between
        argv.push_back(nullptr);

        pid_t pid = fork();
        if (pid == 0) {
            setpgid(0,0);
            execv(argv[0], argv.data());
            perror("execv");
            _exit(127);
        } else if (pid > 0) {
            pids.push_back(pid);
            cout << "[run] started sender " << name << " pid=" << pid << "\n";
        }
        for (auto s : argv) if (s) free(s);
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    // wait for senders/receivers to finish (broker keeps running)
    for (pid_t pid : pids) {
        int status = 0;
        if (waitpid(pid, &status, 0) > 0) {
            cout << "[run] pid=" << pid << " exited status=" << status << "\n";
        }
    }

    cout << "[run] all child senders/receivers finished. Broker still running (kill manually if desired).\n";
    return 0;
}
