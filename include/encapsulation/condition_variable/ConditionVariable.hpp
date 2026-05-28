#pragma once

#include <condition_variable>
#include <chrono>

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/condition_variable/IConditionVariable.hpp"

class ConditionVariable : public virtual IConditionVariable
{
    public:
        ConditionVariable() = default; 
        ~ConditionVariable() = default;

        void wait(std::unique_lock<std::mutex> &lock) override {
            _variable.wait(lock);
        }

        void notifyAll() override {
            _variable.notify_all();
        }

        void notifyOne() override {
            _variable.notify_one();
        }

        bool isTimeElapsed(std::unique_lock<std::mutex> &lock, std::chrono::milliseconds wait_time) override {
            std::cv_status status = _variable.wait_for(lock, wait_time);
            if (status == std::cv_status::no_timeout)
                return false;
            return true;
        }

    private:
        std::condition_variable _variable;
};
