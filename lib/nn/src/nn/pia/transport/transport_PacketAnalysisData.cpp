#include "nn/pia/transport/transport_PacketAnalysisData.h"
#include "nn/pia/transport/transport_AnalysisPrinter.h"

namespace nn {
namespace pia {
namespace transport {
// 0x00457B28 (name is ours)
s32 nn::pia::transport::PacketAnalysisData::AddProtocol(nn::pia::transport::ProtocolId protocolId)
{
    if (m_ProtocolNum >= PROTOCOL_NUM_MAX) {
        return -1;
    }
    m_ProtocolData[m_ProtocolNum].m_ProtocolId = protocolId;
    return m_ProtocolNum++;
}

// 0x00457B54 | fefates:bytes [tier B]
void nn::pia::transport::PacketAnalysisData::ClearCounters()
{
    for (u32 i = 0; i < m_ProtocolNum; i++) {
        m_ProtocolData[i].m_PacketNum = 0;
        m_ProtocolData[i].m_Size = 0;
    }
    m_ElapsedMSec = 0;
    m_PacketNum = 0;
    m_Size = 0;
}

// 0x00457B94 | fefates:bytes [tier B]
void nn::pia::transport::PacketAnalysisData::ClearExceptName()
{
    for (u32 i = 0; i < PROTOCOL_NUM_MAX; i++) {
        m_ProtocolData[i].m_ProtocolId = ProtocolId::INVALID;
        m_ProtocolData[i].m_PacketNum = 0;
        m_ProtocolData[i].m_Size = 0;
        m_ProtocolData[i].m_TotalPacketNum = 0;
        m_ProtocolData[i].m_TotalSize = 0;
    }
    m_ProtocolNum = 0;
    m_ElapsedMSec = 0;
    m_TotalSize = 0;
    m_PacketNum = 0;
    m_Size = 0;
    m_TotalPacketNum = 0;
}

// 0x00457C08 (name is ours)
nn::pia::transport::PacketAnalysisData::ProtocolData::ProtocolData() : m_ProtocolId(ProtocolId::INVALID)
{
}

// 0x00736014 | fefates:bytes [tier B]
s32 nn::pia::transport::PacketAnalysisData::GetIndex(nn::pia::transport::ProtocolId protocolId) const
{
    for (u32 i = 0; i < m_ProtocolNum; i++) {
        if (m_ProtocolData[i].m_ProtocolId == protocolId) {
            return i;
        }
    }
    return -1;
}

} // namespace transport
} // namespace pia
} // namespace nn
