#pragma once

#include <vector>

#include "thread/Thread.hpp"
#include "safe_queue/SafeQueue.hpp"

class ThreadPool
{
    public:
        void consume_task() {
            while (true) {
                auto func = _tasks.pop();
            
                if(!func)
                    break;
                func();
            }
        }

        void push_task(std::function<void> &task) {
            _tasks.push(task);
        }

        explicit ThreadPool(unsigned int nb_thread) {
            for (unsigned int i = 0; i < nb_thread; i++) {
                _thread.emplace_back();
            }
            for (unsigned int i = 0; i < nb_thread; i++) {
                _thread[i].start(&ThreadPool::consume_task, this);
            }
        }

    private:
        std::vector<Thread> _thread;
        SafeQueue<std::function<void>> _tasks;
};
