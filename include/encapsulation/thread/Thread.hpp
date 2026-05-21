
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

        Status getStatus() override {
            return _status;
        }

        void start(std::function<void *(void *)> function, void *args) override {
            _status = Status::Running;
            _thread = std::thread(function, args);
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
