#include "byteswap.h"
#include "nn/nex/nex_NATCheckMessage.h"

namespace nn {
namespace nex {
// 0x0037A694 (name is ours)
nn::nex::NATCheckMessage::NATCheckMessage() : m_Type(0), m_Port(0), m_Address(0), m_Unknown0xC(0)
{
}

// (empty: armlink replaced the calls by a nop, the body is not in the binary)
nn::nex::NATCheckMessage::~NATCheckMessage()
{
}

// 0x0037A62C | fefates:bytes [tier C]
void nn::nex::NATCheckMessage::ToNetworkByteOrder()
{
    m_Type = ByteSwap32(m_Type);
    m_Port = ByteSwap32(m_Port);
    m_Address = ByteSwap32(m_Address);
    m_Unknown0xC = ByteSwap32(m_Unknown0xC);
}

// 0x0037A660 (name is ours)
void nn::nex::NATCheckMessage::ToHostByteOrder()
{
    m_Type = ByteSwap32(m_Type);
    m_Port = ByteSwap32(m_Port);
    m_Address = ByteSwap32(m_Address);
    m_Unknown0xC = ByteSwap32(m_Unknown0xC);
}

} // namespace nex
} // namespace nn
