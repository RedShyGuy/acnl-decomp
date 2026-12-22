// inet_SocketOpen.cpp (file name is ours): Socket::Open without arguments was a file of its own

#include "nn/pia/inet/inet_Socket.h"

namespace nn {
namespace pia {
namespace inet {
namespace {
// the socket type of Open() (a datagram socket of the socket service)
const int SOCKET_TYPE_DATAGRAM = 2;
} // namespace

// 0x00412698 | fefates:callgraph [tier C]
nn::Result nn::pia::inet::Socket::Open()
{
    return Open(SOCKET_TYPE_DATAGRAM, 0);
}
} // namespace inet
} // namespace pia
} // namespace nn
