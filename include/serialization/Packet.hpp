#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <utility>

namespace plazza {

// Lightweight packet type used for IPC framing. The concrete pack/unpack
// operators will be implemented in the serialization module.
struct Packet {
    std::vector<std::uint8_t> data;

    Packet() = default;
    explicit Packet(std::vector<std::uint8_t> d) : data(std::move(d)) {}
};

// Convenience helpers to create textual packets
inline Packet makeTextPacket(const std::string &s) {
    return Packet(std::vector<std::uint8_t>(s.begin(), s.end()));
}

} // namespace plazza
