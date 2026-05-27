#include "WakeableCin.hpp"

#include <unistd.h>
#include <sys/select.h>

#include <iostream>

WakeableCin::WakeableCin() { (void)pipe(_pipe); }
WakeableCin::~WakeableCin() { close(_pipe[0]); close(_pipe[1]); }

void WakeableCin::wake() {
    char b = 1;
    (void)write(_pipe[1], &b, 1);
}

bool WakeableCin::getline(std::string& out) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    FD_SET(_pipe[0], &fds);

    select(std::max(STDIN_FILENO, _pipe[0]) + 1, &fds, nullptr, nullptr, nullptr);

    if (FD_ISSET(_pipe[0], &fds)) return false;
    return (bool)std::getline(std::cin, out);
}
