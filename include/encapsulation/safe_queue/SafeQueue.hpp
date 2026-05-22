#pragma once

#include <queue>
#include <condition_variable>

#include "encapsulation/safe_queue/ISafeQueue.hpp"

#include "encapsulation/mutex/Mutex.hpp"
#include "encapsulation/mutex/scoped_lock/ScopedLock.hpp"

template<typename T>
class SafeQueue : public virtual ISafeQueue<T>
{   
    public:
        SafeQueue() = default;
        ~SafeQueue() = default;

        void push(const T &value) override {
            ScopedLock scoped_lock(&_mutex);
            _queue.push(value);
            _condition_variable.notify_one();
        }

        bool tryPop(T &value) override {
            ScopedLock scoped_lock(&_mutex);
            
            if (_queue.empty())
                return false;
            
            value = _queue.front();
            _queue.pop();
            return true;
        }

        T pop() override {
            ScopedLock scoped_lock(&_mutex);
            
            while (_queue.empty()) {
                _condition_variable.wait(lock);
            }
            
            T value = _queue.front();
            _queue.pop();
            return value;
        }

        bool empty() {
            ScopedLock scoped_lock(&_mutex);
            return _queue.empty();
        }

        size_t size() {
            ScopedLock scoped_lock(&_mutex);
            return _queue.size();
        }

    private:
        std::queue<T> _queue;
        Mutex _mutex
        std::condition_variable _condition_variable;
};
