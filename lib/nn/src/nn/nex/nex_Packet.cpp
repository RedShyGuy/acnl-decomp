#include "nn/nex/nex_Packet.h"

namespace nn {
namespace nex {
// 0x003D03CC | fefates:callgraph [tier C]
nn::nex::Packet::Packet()
    : m_pChainNext(NULL), m_pChainPrev(NULL), m_pTempNext(NULL), m_pTempPrev(NULL), m_pHistoryNext(NULL), m_pHistoryPrev(NULL),
      m_MessageVersion(0), m_SourcePort(0), m_DestinationPort(0), m_TypeFlags(0), m_Unknown0x64(0),
      m_SessionId(0), m_Unknown0x66(0), m_Unknown0x67(0), m_SubstreamId(0), m_Unknown0x86(0), m_Unknown0x88(0),
      m_IsHeaderV1Valid(false), m_Unknown0x8C(0), m_pPayload(NULL)
{
    m_PacketSignature.m_Size = 0;
    m_Signature.m_Size = 0;
}

// 0x003D0560 slot 0x00
// 0x003D04C0 (deleting dtor)
nn::nex::Packet::~Packet()
{
    if (m_pPayload != NULL) {
        m_pPayload->ReleaseRef();
    }
}

} // namespace nex
} // namespace nn
