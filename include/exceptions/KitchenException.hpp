#pragma once

#include <string>
#include <exception>

namespace plazza
{

class KitchenException : public std::exception
{
public:
    KitchenException(const std::string& msg): _msg(msg) {}
    const char* what() const noexcept override { return _msg.c_str(); }
private:
    std::string _msg;
};

} // namespace plazza
