#pragma once

class IScopedLock
{
    virtual void lockMutex() = 0;
    virtual void unlockMutex() = 0;
};
