#include "serialization/PacketIO.hpp"
#include "ipc/socket/Socket.hpp"

#include <cstdint>
#include <cstring>

using plazza::MessageType;

namespace plazza {

void writePacket(Socket& socket, const Packet& packet)
{
    // format: | type(1) | size(4, network) | payload(size) |
    std::uint32_t size = static_cast<std::uint32_t>(packet.data.size());
    std::uint32_t netSize = htonl(size);

    unsigned char header[5];
    header[0] = static_cast<unsigned char>(packet.type);
    std::memcpy(header + 1, &netSize, sizeof(netSize));
    socket.writeAll(header, sizeof(header));
    if (!packet.data.empty())
        socket.writeAll(packet.data.data(), packet.data.size());
}

Packet readPacket(Socket& socket)
{
    unsigned char header[5];
    socket.readAll(header, sizeof(header));
    MessageType type = static_cast<MessageType>(header[0]);
    std::uint32_t netSize = 0;
    std::memcpy(&netSize, header + 1, sizeof(netSize));
    std::uint32_t size = ntohl(netSize);

    Packet packet;
    packet.type = type;
    packet.data = socket.readBytes(size);
    return packet;
}

Socket& operator<<(Socket& socket, const plazza::Packet& packet)
{
    plazza::writePacket(socket, packet);
    return socket;
}

Socket& operator>>(Socket& socket, plazza::Packet& packet)
{
    packet = plazza::readPacket(socket);
    return socket;
}

} // namespace plazza
