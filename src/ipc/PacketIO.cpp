#include "serialization/PacketIO.hpp"
#include "ipc/socket/Socket.hpp"

#include <cstdint>

namespace plazza {

void writePacket(Socket& socket, const Packet& packet)
{
    std::uint32_t size = static_cast<std::uint32_t>(packet.data.size());
    std::uint32_t netSize = htonl(size);

    socket.writeAll(&netSize, sizeof(netSize));
    if (!packet.data.empty())
        socket.writeAll(packet.data.data(), packet.data.size());
}

Packet readPacket(Socket& socket)
{
    std::uint32_t netSize = 0;

    socket.readAll(&netSize, sizeof(netSize));
    std::uint32_t size = ntohl(netSize);

    Packet packet;
    packet.data = socket.readBytes(size);
    return packet;
}

} // namespace plazza
