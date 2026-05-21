#pragma once

#include "safe_queue/SafeQueue.hpp"
#include <thread>
#include <atomic>
#include <iostream>
#include <chrono>
#include <functional>

using namespace std::chrono_literals;


class Consumer
{
    public:
        void consume(SafeQueue<int> &safe_queue)
        {
            while (_stop > 0) {
                int value = 0;

                if (safe_queue.empty()) {
                    std::this_thread::sleep_for(1000ms);
                    continue;
                }

                if (safe_queue.tryPop(value)) {
                    std::cout << "consumed value: " << value << std::endl;
                    _stop--;
                }
            }
        }

        explicit Consumer(SafeQueue<int> &safe_queue, unsigned int stop) : _stop(stop) {
            _thread = std::thread(&Consumer::consume, this, std::ref(safe_queue));
        }

        ~Consumer()
        {
            if (_thread.joinable())
                _thread.join();
        }

    private:
        std::thread _thread;
        std::atomic<unsigned int> _stop;
};
