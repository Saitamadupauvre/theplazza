#pragma once

#include "encapsulation/mutex/Mutex.hpp"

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
