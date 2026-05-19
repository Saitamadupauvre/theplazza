#pragma once

namespace plazza
{

class NumberParser
{
public:
    static double parseDouble(const char *value, const char *name);
    static long long parseInteger(const char *value, const char *name);
};

} // namespace plazza