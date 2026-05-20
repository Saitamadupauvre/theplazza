#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <cstddef>

template <typename T>
class SafeQueue {
public:
    SafeQueue() = default;
    ~SafeQueue() {
        _condVar.notify_all();
    }

    SafeQueue(const SafeQueue&) = delete;
    SafeQueue& operator=(const SafeQueue&) = delete;

    void push(T value) {
        std::lock_guard<std::mutex> lock(_mutex);
        _queue.push(value);
        
        _condVar.notify_one();
    }

    bool tryPop(T &value) {
        std::lock_guard<std::mutex> lock(_mutex);
        
        if (_queue.empty()) {
            return false;
        }
        
        value = _queue.front();
        _queue.pop();
        return true;
    }

    T pop() {
        std::unique_lock<std::mutex> lock(_mutex);
        
        _condVar.wait(lock, [this]() { 
            return !_queue.empty(); 
        });
        
        T value = _queue.front();
        _queue.pop();
        return value;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _queue.empty();
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _queue.size();
    }

private:
    std::queue<T>           _queue;
    mutable std::mutex      _mutex;
    std::condition_variable _condVar;
};
