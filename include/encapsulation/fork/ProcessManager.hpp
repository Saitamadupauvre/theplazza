#pragma once
#include <functional>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <exception>
#include <string>

class ProcessManager
{
public:
    using ChildFunction = std::function<void()>;
    using OnExitFunction = std::function<void(int)>;

    ProcessManager() = default;
    ~ProcessManager() { cleanChildren();};

    template<typename F>
    pid_t forkChild(F&& fn, OnExitFunction onExit = nullptr)
    {
        pid_t pid = fork();

        if (pid < 0) {
            throw ProcessManagerException("fork failed");
        }
        else if (pid == 0) {
            std::forward<F>(fn)();
            _exit(0);
        }
        else {
            _children.push_back(ChildInfo{pid, onExit});
            return pid;
        }
    }

    void cleanChildren() {
            for (auto it = _children.begin(); it != _children.end();) {
        int status;
        pid_t ret = waitpid(it->pid, &status, WNOHANG);

        if (ret > 0) {
            if (it->onExit) {
                it->onExit(status);
            }
            it = _children.erase(it);
        } else {
            ++it;
        }
    }
    };

    void killChildren(int sig = SIGKILL) {
        for (const auto &child : _children) {
            if (child.pid > 0) {
                ::kill(child.pid, sig);
            }
        }

        for (auto it = _children.begin(); it != _children.end();) {
            int status;
            pid_t ret = waitpid(it->pid, &status, 0);

            if (ret > 0 || ret == -1) {
                if (ret > 0 && it->onExit) {
                    it->onExit(status);
                }
                it = _children.erase(it);
            } else {
                ++it;
            }
        }
    }

    class ProcessManagerException : public std::exception
    {
    public:
        ProcessManagerException(const std::string& msg): _msg(msg) {}
        const char* what() const noexcept override { return _msg.c_str(); }
    private:
        std::string _msg;
    };

private:
    struct ChildInfo {
        pid_t pid;
        OnExitFunction onExit;
    };

    std::vector<ChildInfo> _children;
};