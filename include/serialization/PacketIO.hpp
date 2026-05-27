#pragma once

#include "serialization/Packet.hpp"

class Socket;

namespace plazza {

void writePacket(Socket& socket, const Packet& packet);
Packet readPacket(Socket& socket);

} // namespace plazza
