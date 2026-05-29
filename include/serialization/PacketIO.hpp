#pragma once

#include "serialization/Packet.hpp"

class Socket;

namespace plazza {

void writePacket(Socket& socket, const Packet& packet);
Packet readPacket(Socket& socket);

Socket& operator<<(Socket& socket, const Packet& packet);
Socket& operator>>(Socket& socket, Packet& packet);

} // namespace plazza
