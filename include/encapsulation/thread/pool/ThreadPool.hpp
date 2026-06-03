#pragma once

#include <vector>
#include <functional>
#include <atomic>
#include <memory>

#include "encapsulation/thread/Thread.hpp"
#include "encapsulation/safe_queue/SafeQueue.hpp"

class ThreadPool
{
    public:
        explicit ThreadPool(unsigned int nb_thread) {
            _thread.reserve(nb_thread);
            for (unsigned int i = 0; i < nb_thread; i++) {
                _thread.emplace_back(std::make_unique<Thread>());
            }
            for (unsigned int i = 0; i < nb_thread; i++) {
                _thread[i]->start([this]() { consume_task(); });
            }
        }

        ~ThreadPool() {
            shutdown();
        }

        void push_task(std::function<void()> task) {
            _tasks.push(std::move(task));
        }

        void shutdown() {
            if (_stopped.exchange(true)) {
                return;
            }

            for (std::size_t i = 0; i < _thread.size(); ++i) {
                _tasks.push(std::function<void()>{});
            }

            for (auto &thread : _thread) {
                thread->wait();
            }
        }

    private:
        void consume_task() {
            while (true) {
                auto func = _tasks.pop();
            
                if(!func)
                    break;
                func();
            }
        }

    private:
        std::vector<std::unique_ptr<Thread>> _thread;
        SafeQueue<std::function<void()>> _tasks;
        std::atomic<bool> _stopped{false};
};
