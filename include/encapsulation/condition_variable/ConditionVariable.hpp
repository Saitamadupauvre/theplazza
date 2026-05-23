#pragma once

#include <condition_variable>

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

    private:
        std::condition_variable _variable;
};
