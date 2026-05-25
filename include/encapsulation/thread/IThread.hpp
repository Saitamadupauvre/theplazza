#pragma once

#include <bits/stdc++.h>

enum class Status {
    Started,
    Running,
    Dead,
};

class IThread
{
    public:
        ~IThread() = default;
        virtual Status getStatus() = 0;
        virtual void start(std::function<void()> function) = 0;
        virtual void wait() = 0;
};
