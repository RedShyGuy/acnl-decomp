#include "nn/nex/nex_PacketDispatchQueue.h"
#include "nn/nex/nex_PacketIn.h"

namespace nn {
namespace nex {
namespace {
// a is a == b or after b (the sequence ids wrap around)
inline bool IsNotBefore(u16 a, u16 b)
{
    return a == b || static_cast<s16>(a - b) > 0;
}
} // namespace

// 0x00394534 | mk7dlp:bytes [tier A]
nn::nex::PacketDispatchQueue::PacketDispatchQueue()
{
    SequenceId* pNextSequenceId = &m_NextSequenceId;
    pNextSequenceId->m_Value = 1;
}

// 0x003941B8 | fefates:bytes [tier B]
nn::nex::PacketIn* nn::nex::PacketDispatchQueue::GetNextToDispatch()
{
    PacketIn* pPacket = NULL;
    PacketMap::iterator it = m_Packets.find(m_NextSequenceId);
    PacketMap::iterator end = m_Packets.end();
    if (!(it == end)) {
        pPacket = it->second;
        m_NextSequenceId.m_Value++;
    }
    return pPacket;
}

// 0x00394244 | fefates:bytes [tier B]
void nn::nex::PacketDispatchQueue::Purge()
{
    PacketMap::iterator it = m_Packets.begin();
    while (it != m_Packets.end()) {
        it->second->ReleaseRef();
        m_Packets.erase(it++);
    }
}

// 0x00394324 | fefates:bytes [tier B]
void nn::nex::PacketDispatchQueue::Queue(nn::nex::PacketIn* pPacket)
{
    if (!IsNotBefore(pPacket->m_SequenceId.m_Value, m_NextSequenceId.m_Value)) {
        return;
    }
    if (m_Packets.find(pPacket->m_SequenceId) != m_Packets.end()) {
        return;
    }
    pPacket->AcquireRef();
    m_Packets[SequenceId(pPacket->m_SequenceId.m_Value)] = pPacket;
}

} // namespace nex
} // namespace nn

