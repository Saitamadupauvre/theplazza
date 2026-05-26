#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <utility>

namespace plazza {

// Message types used in the IPC protocol
enum class MessageType : std::uint8_t {
    Order = 1,
    Done  = 2,
    Ack   = 3,
    Nack  = 4,
    StatusRequest = 5,
    StatusReply   = 6,
    Exit  = 7
};

// Framed packet used for IPC. `type` is the message type, `data` holds
// the payload bytes (may be textual or binary depending on message).
struct Packet {
    MessageType type{MessageType::Order};
    std::vector<std::uint8_t> data;

    Packet() = default;
    Packet(MessageType t, std::vector<std::uint8_t> d) : type(t), data(std::move(d)) {}
};

// Convenience helpers to create textual packets
inline Packet makeTextPacket(MessageType t, const std::string &s) {
    return Packet(t, std::vector<std::uint8_t>(s.begin(), s.end()));
}

} // namespace plazza
