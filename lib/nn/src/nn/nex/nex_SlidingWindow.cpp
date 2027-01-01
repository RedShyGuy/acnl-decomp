#include "nn/nex/nex_SlidingWindow.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_PacketOut.h"
#include "nn/nex/nex_Scheduler.h"

namespace nn {
namespace nex {

// 0x0036E1AC | fefates:bytes [tier B]
nn::nex::SlidingWindow::SlidingWindow(unsigned short windowSize, unsigned int maxPackets)
    : m_Lock(0x20000000)
{
    m_WindowSize = windowSize;
    m_NextSequenceId.m_Value = 1;
    m_NextToSend.m_Value = 1;
    m_FirstUnacked.m_Value = 1;
    m_MaxPackets = maxPackets;
    m_DataPacketCount = 0;
}

// 0x0036E298 (name is ours)
nn::nex::SlidingWindow::~SlidingWindow()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    Purge();
}

// 0x0036D8D8 (name is ours)
void nn::nex::SlidingWindow::Acknowledge(const nn::nex::LogicalClockTmpl<unsigned short, short>& sequenceId, nn::nex::qMap<unsigned int, unsigned int>* pIdCounts)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    PacketMap::iterator it = m_Packets.find(sequenceId);
    if (it == m_Packets.end()) {
        return;
    }
    PacketOut* pPacket = it->second;
    u32 id = pPacket->m_Unknown0x148;
    if (id != 0) {
        qMap<u32, u32>::iterator idIt = pIdCounts->find(id);
        if (idIt != pIdCounts->end() && --idIt->second == 0) {
            ScopedCS idLock(Network::GetInstance()->m_IdLock);
            Network::GetInstance()->m_ReleasedIds.push_back(id);
            pIdCounts->erase(id);
        }
    }
    pPacket->m_Unknown0x131 = 1;
    m_Packets.erase(it++);
    if (sequenceId.m_Value == m_FirstUnacked.m_Value) {
        m_FirstUnacked.m_Value = it == m_Packets.end() ? m_NextSequenceId.m_Value : it->first.m_Value;
    }
    if (pPacket->GetType() == Packet::TYPE_DATA) {
        m_DataPacketCount--;
    }
    pPacket->ReleaseRef();
}

// 0x0036DC5C (name is ours)
nn::nex::PacketOut* nn::nex::SlidingWindow::GetNextPacketToSend()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    PacketOut* pPacket = NULL;
    if (static_cast<s16>(m_NextToSend.m_Value - m_FirstUnacked.m_Value) < m_WindowSize) {
        PacketMap::iterator it = m_Packets.find(m_NextToSend);
        if (it != m_Packets.end()) {
            m_NextToSend.m_Value++;
            pPacket = it->second;
        }
    }
    return pPacket;
}

// 0x0036DD2C (name is ours)
bool nn::nex::SlidingWindow::AddPacket(nn::nex::PacketOut* pPacket)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (m_Packets.find(m_NextSequenceId) != m_Packets.end() || static_cast<s32>(m_MaxPackets - m_Packets.size()) <= 0) {
        return false;
    }
    pPacket->AcquireRef();
    if (pPacket->GetType() == Packet::TYPE_DATA) {
        m_DataPacketCount++;
    }
    m_Packets.operator[](m_NextSequenceId) = pPacket;
    pPacket->m_SequenceId.m_Value = m_NextSequenceId.m_Value;
    m_NextSequenceId.m_Value++;
    return true;
}

// 0x0036DFB0 (name is ours)
void nn::nex::SlidingWindow::Purge()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    PacketMap::iterator it = m_Packets.begin();
    while (it != m_Packets.end()) {
        it->second->ReleaseRef();
        m_Packets.erase(it++);
    }
    m_NextToSend.m_Value = m_NextSequenceId.m_Value;
    m_FirstUnacked.m_Value = m_NextSequenceId.m_Value;
    m_DataPacketCount = 0;
}

// 0x0036E0E0 (name is ours)
nn::nex::PacketOut* nn::nex::SlidingWindow::GetPacket(const nn::nex::LogicalClockTmpl<unsigned short, short>& sequenceId)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    PacketMap::iterator it = m_Packets.find(sequenceId);
    if (it == m_Packets.end()) {
        return NULL;
    }
    return it->second;
}

} // namespace nex
} // namespace nn

