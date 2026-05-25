#pragma once 

template<typename T>
class ISafeQueue {
    public:
        virtual ~ISafeQueue() = default;
        virtual void push(const T &value) = 0;
        virtual T pop() = 0;
        virtual bool tryPop(T &value) = 0;
        virtual T front() = 0;
};
