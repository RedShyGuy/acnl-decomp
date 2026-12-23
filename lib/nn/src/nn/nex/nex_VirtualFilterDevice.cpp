#include "byteswap.h"
#include "nn/nex/nex_VirtualFilterDevice.h"

namespace nn {
namespace nex {
// 0x00394B98 | fefates:bytes [tier B]
bool nn::nex::VirtualFilterDevice::Match(const nn::nex::InetAddress& address)
{
    if (m_Addresses.find(address) != m_Addresses.end()) {
        return true;
    }
    InetAddress anyAddress;
    anyAddress.m_SockAddr.m_Address = ByteSwap32(0);
    anyAddress.m_SockAddr.m_Port = ByteSwap16(ByteSwap16(address.m_SockAddr.m_Port));
    return m_Addresses.find(anyAddress) != m_Addresses.end();
}

} // namespace nex
} // namespace nn

