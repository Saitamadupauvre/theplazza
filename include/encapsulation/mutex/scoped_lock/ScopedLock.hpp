#pragma once

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/mutex/scoped_lock/IScopedLock.hpp"

class ScopedLock : public virtual IScopedLock
{   
    public:
        explicit ScopedLock(Mutex &mutex) : _mutex(mutex) {
            mutex.lock();
        }
        ~ScopedLock() {
            _mutex.unlock();
        }

        void lockMutex() override {
            _mutex.lock();
        }

        void unlockMutex() override {
            _mutex.unlock();
        }

        ScopedLock(const ScopedLock &other) = delete;
        ScopedLock& operator=(const ScopedLock &other) = delete;

    private:
        Mutex &_mutex;
};
