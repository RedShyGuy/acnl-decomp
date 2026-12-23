#include "nn/nex/nex_Router.h"
#include "nn/nex/nex_PacketOut.h"

namespace nn {
namespace nex {
// 0x003D05FC | fefates:bytes-fuzzy [tier B]
bool nn::nex::Router::ShouldRoute(const nn::nex::InetAddress* pAddress)
{
    if (!m_IsEnabled) {
        return false;
    }
    InetAddress via;
    if (!m_pStream->m_RoutingTable.Find(*pAddress, via)) {
        return false;
    }
    return !pAddress->IsSame(via);
}

// 0x003D069C (name is ours)
bool nn::nex::Router::Route(nn::nex::Buffer* pData, const nn::nex::InetAddress* pAddress, unsigned short port)
{
    InetAddress via;
    m_pStream->m_RoutingTable.Find(*pAddress, via);
    PacketOut* pPacket = RoutingStream::CreatePacket(pData, RoutingStream::PACKET_TYPE_FORWARD, pAddress);
    if (pPacket == NULL) {
        return false;
    }
    if ((pPacket->m_TypeFlags & PacketOut::FLAG_NEED_ACK) && pPacket->m_pTimeout == NULL) {
        delete pPacket;
        return false;
    }
    pPacket->m_Address.m_SockAddr = via.m_SockAddr;
    bool result = m_pStream->m_pTransport->SendPacket(port, m_pStream->m_Type, PORT, PORT, pPacket, true);
    pPacket->ReleaseRef();
    return result;
}

// 0x003D07C8 | fefates:bytes-fuzzy [tier B]
nn::nex::Router::Router() : m_IsEnabled(false), m_IsRegistered(false)
{
    m_pPortMap = new PortMap();
    m_pStream = new RoutingStream();
}

// 0x003D0988 slot 0x00 | fefates:bytes-fuzzy
// 0x003D0958 (deleting dtor)
nn::nex::Router::~Router()
{
    if (m_IsRegistered && m_pStream->m_pTransport != NULL) {
        m_IsRegistered = !m_pStream->m_pTransport->m_StreamManager.UnregisterStream(static_cast<Stream::Type>(m_pStream->m_Type), PORT);
    }
    delete m_pPortMap;
    delete m_pStream;
}

} // namespace nex
} // namespace nn

