#pragma once

#include "IMutex.hpp"
#include <mutex>


class Mutex : public virtual IMutex
{
    public:
        Mutex() {}
        ~Mutex() = default;

        void lock() override {
            _locked.lock();
        }

        void unlock() override {
            _locked.unlock();
        }
        
        void trylock() override {
            if (!_locked.try_lock())
                std::cout << "try lock failed\n";
        }

        Mutex(const Mutex &other) = delete;
        Mutex& operator=(const Mutex &other) = delete;

        private:
            std::mutex _locked;
    };
    
class ScopedLock
{   
    public:
        explicit ScopedLock(Mutex &mutex) : _mutex(mutex) {
            mutex.lock();
        }
        ~ScopedLock() {
            _mutex.unlock();
        }

        ScopedLock(const ScopedLock &other) = delete;
        ScopedLock& operator=(const ScopedLock &other) = delete;

    private:
        Mutex &_mutex;
};

class Context
{
    public:
        Context(unsigned int ref, unsigned int n) : _ref(ref), _n(n) {}

        ~Context() = default;

        Mutex _lock;
        unsigned int _ref;
        unsigned int _n;
};
