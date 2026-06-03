#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <utility>

namespace plazza {

enum class MessageType : std::uint8_t {
    Order = 1,
    Done  = 2,
    Ack   = 3,
    Nack  = 4,
    StatusRequest = 5,
    StatusReply   = 6,
    Exit  = 7
};

struct Packet {
    MessageType type{MessageType::Order};
    std::vector<std::uint8_t> data;

    Packet() = default;
    Packet(MessageType t, std::vector<std::uint8_t> d) : type(t), data(std::move(d)) {}
};

inline Packet makeTextPacket(MessageType t, const std::string &s) {
    return Packet(t, std::vector<std::uint8_t>(s.begin(), s.end()));
}

} // namespace plazza
