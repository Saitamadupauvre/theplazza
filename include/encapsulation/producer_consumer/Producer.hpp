#pragma once
#include <thread>
#include <atomic>
#include <iostream>

#include "safe_queue/SafeQueue.hpp"
#include <random>
#include <functional>



class Producer
{   
    public:
        void produce(SafeQueue<int> &safe_queue) {
            while (_stop > 0) {
                std::random_device dev;
                std::mt19937 rng(dev());
                std::uniform_int_distribution<std::mt19937::result_type> dist6(1,6);
        
                int nb_push = dist6(rng);
                std::cout << "produced value: " << nb_push << std::endl;
                safe_queue.push(nb_push);

                _stop--;
            }
        }

        explicit Producer(SafeQueue<int> &safe_queue, unsigned int stop) : _stop(stop) {
            _thread = std::thread(&Producer::produce, this, std::ref(safe_queue));
        }
        
        ~Producer()
        {
            if (_thread.joinable())
                _thread.join();
        }
    private:
        std::thread _thread;
        std::atomic<unsigned int> _stop;
};
