#pragma once

#include <deque>
#include <condition_variable>
#include <iostream>
#include <thread>

#include "encapsulation/safe_queue/ISafeQueue.hpp"
#include "encapsulation/condition_variable/ConditionVariable.hpp"

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/mutex/scoped_lock/ScopedLock.hpp"

template<typename T>
class SafeQueue : public virtual ISafeQueue<T>
{   
    public:
        SafeQueue() = default;
        ~SafeQueue() = default;

        void push(const T &value) override {
            ScopedLock scoped_lock(_mutex);
            _queue.push_back(value);
            _condition_variable.notifyOne();
        }

        void pushFront(const T &value) {
            ScopedLock scoped_lock(_mutex);
            _queue.push_front(value);
            _condition_variable.notifyOne();
        }

        T pop() override {
            std::unique_lock<std::mutex> lock(_mutex.getOriginMutex());
            while (_queue.empty()) {
                _condition_variable.wait(lock);
            }
            T value = _queue.front();
            _queue.pop_front();
            return value;
        }

        bool tryPop(T &value) override {
            ScopedLock scoped_lock(_mutex);
            if (_queue.empty()) {
                return false;
            }
            value = _queue.front();
            _queue.pop_front();
            return true;
        }

        T front() override {
            ScopedLock scoped_lock(_mutex);
            return _queue.front();
        }

        bool empty() {
            ScopedLock scoped_lock(_mutex);
            return _queue.empty();
        }

        size_t size() {
            ScopedLock scoped_lock(_mutex);
            return _queue.size();
        }

    private:
        std::deque<T> _queue;
        Mutex _mutex;
        ConditionVariable _condition_variable;
};
