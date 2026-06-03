#pragma once

#include "encapsulation/mutex/scoped_lock/ScopedLock.hpp"

class IConditionVariable {
    public:
        ~IConditionVariable() = default;
        virtual void notifyOne() = 0;
        virtual void notifyAll() = 0;
        virtual void wait(std::unique_lock<std::mutex> &lock) = 0;

        virtual bool isTimeElapsed(std::unique_lock<std::mutex> &lock,
            std::chrono::milliseconds wait_time) = 0;
};
