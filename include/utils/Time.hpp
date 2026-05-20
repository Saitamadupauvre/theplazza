#pragma once

#include <chrono>
#include <thread>

namespace plazza
{

class Duration {
public:
    Duration() noexcept = default;

    static Duration fromMilliseconds(long long ms) noexcept { return Duration(std::chrono::milliseconds(ms)); }

    static Duration fromSeconds(double seconds) noexcept
    {
        return Duration(std::chrono::milliseconds(static_cast<long long>(seconds * 1000.0)));
    }

    static Duration fromSecondsWithMultiplier(double seconds, double multiplier) noexcept
    {
        return fromMilliseconds(static_cast<long long>(seconds * multiplier * 1000.0));
    }

    long long toMilliseconds() const noexcept { return std::chrono::duration_cast<std::chrono::milliseconds>(_d).count(); }

    std::chrono::milliseconds chrono() const noexcept { return _d; }

private:
    explicit Duration(std::chrono::milliseconds d) noexcept : _d(d) {}

    std::chrono::milliseconds _d{0};
};

class Clock {
public:
    using time_point = std::chrono::steady_clock::time_point;

    static time_point now() noexcept { return std::chrono::steady_clock::now(); }

    static void sleep_for(const Duration &dur) noexcept { std::this_thread::sleep_for(dur.chrono()); }

    static long long sinceMs(const time_point &tp) noexcept
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(now() - tp).count();
    }
};

using TimePoint = Clock::time_point;

} // namespace plazza
