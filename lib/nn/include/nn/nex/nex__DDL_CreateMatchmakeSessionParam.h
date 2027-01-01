#pragma once

#include "decomp.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_MatchmakeSession.h"
#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/nex_qList.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex32_DDL_CreateMatchmakeSessionParamE @ 0x008CF2B0
// vtable 0x008FF648 (vptr 0x008FF650), offset_to_top 0, 2 entries
class _DDL_CreateMatchmakeSessionParam : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_CreateMatchmakeSessionParam() : m_StructureVersion(0) {}
    // 0x003CA8A0 (deleting dtor)
    // (not inlined: CreateMatchmakeSessionParam's destructor calls it)
    __declspec(noinline) virtual ~_DDL_CreateMatchmakeSessionParam() {} // 0x003CA8B0 slot 0x00
    // (inline in MatchmakeExtensionProtocolClient::CallCreateMatchmakeSession)
    static inline void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_CreateMatchmakeSessionParam& data)
    {
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 start = 0;
        if (!isWithoutHeader) {
            DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
            start = pMessage->m_pBuffer->m_ContentSize;
            _Type_uint32::Add(pMessage, 0);
        }
        _DDL_MatchmakeSession::Add(pMessage, data.m_SourceMatchmakeSession);
        _Type_qlist<_Type_uint32>::Add(pMessage, data.m_AdditionalParticipants);
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_GatheringIdForParticipationCheck), sizeof(u32));
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_CreateMatchmakeSessionOption), sizeof(u32));
        _Type_string::Add(pMessage, data.m_JoinMessage);
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ParticipationCount), sizeof(u16));
        if (!isWithoutHeader) {
            u32 end = pMessage->m_pBuffer->m_ContentSize;
            pMessage->SetLength(start);
            _Type_uint32::Add(pMessage, end - start - sizeof(u32));
            pMessage->SetLength(end);
        }
    }

    // (the layout is from pia::inet::NexMatchmakeSession; the names are ours)
    u8 m_StructureVersion;                         // 0x04
    MatchmakeSession m_SourceMatchmakeSession; // 0x08
    qList<u32> m_AdditionalParticipants;     // 0xB8
    u32 m_GatheringIdForParticipationCheck;  // 0xD0
    u32 m_CreateMatchmakeSessionOption;      // 0xD4
    String m_JoinMessage;                    // 0xD8
    u16 m_ParticipationCount;                // 0xE0
};
ASSERT_OFFSET(_DDL_CreateMatchmakeSessionParam, m_AdditionalParticipants, 0xB8);
ASSERT_OFFSET(_DDL_CreateMatchmakeSessionParam, m_JoinMessage, 0xD8);
ASSERT_SIZE(_DDL_CreateMatchmakeSessionParam, 0xE8); // (with the padding of the 8 byte alignment)
} // namespace nex
} // namespace nn
