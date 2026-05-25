#pragma once

#include "IMutex.hpp"
#include <mutex>

#include <iostream>


class Mutex : public virtual IMutex
{
    public:
        Mutex() = default;
        ~Mutex() = default;

        void lock() override {
            _mutex.lock();
        }

        void unlock() override {
            _mutex.unlock();
        }
        
        void trylock() override {
            if (!_mutex.try_lock())
                std::cout << "try lock failed\n";
        }

        std::mutex &getOriginMutex() override {
            return _mutex;
        }

        Mutex(const Mutex &other) = delete;
        Mutex& operator=(const Mutex &other) = delete;

    private:
        std::mutex _mutex;
};

