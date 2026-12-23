#include "nn/pia/transport/transport_PacketHandler_Iterator.h"

namespace nn {
namespace pia {
namespace transport {

// 0x00734D3C | fefates:bytes [tier B]
const nn::pia::transport::ProtocolMessageReader* nn::pia::transport::PacketHandler::Iterator::GetMessageReader() const
{
    return m_pPacketHandler->m_MessageReader.IsValid() ? &m_pPacketHandler->m_MessageReader : NULL;
}

} // namespace transport
} // namespace pia
} // namespace nn
