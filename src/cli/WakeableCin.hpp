#pragma once

#include <string>

class WakeableCin {
public:
    WakeableCin();
    ~WakeableCin();

    bool getline(std::string& out);
    void wake();

private:
    int _pipe[2];
};
