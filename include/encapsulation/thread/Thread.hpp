
#pragma once

#include <stdlib.h>
#include <pthread.h>

#include <thread>
#include <iostream>
#include "IThread.hpp"

struct Data {
    std::function<void *(void *)> function;
    void *args;
};

class Thread : public virtual IThread
{
    public:
        explicit Thread() : 
        _status(Status::Started) {}

        ~Thread() override {
            if (_thread.joinable())
                _thread.join();
        }

        Status getStatus() override {
            return _status;
        }

        void start(std::function<void()> function) override {
            _status = Status::Running;
            _thread = std::thread(function);
        }

        void wait() override {
            _thread.join();
        }

        Thread(const Thread&) = delete;
        Thread& operator=(const Thread&) = delete;

    private:
        Status _status;
        std::thread _thread;
};
