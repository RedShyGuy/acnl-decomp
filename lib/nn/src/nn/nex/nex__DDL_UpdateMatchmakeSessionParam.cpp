#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex__DDL_UpdateMatchmakeSessionParam.h"

namespace nn {
namespace nex {
// 0x003CAE2C (name is ours)
void nn::nex::_DDL_UpdateMatchmakeSessionParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_UpdateMatchmakeSessionParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, REVISION);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_GatheringId), sizeof(u32));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ModificationFlags), sizeof(u32));
    _Type_qvector<_Type_uint32>::AddInline(pMessage, data.m_Attributes);
    *pMessage << data.m_IsOpenParticipation;
    _Type_qvector<_Type_byte>::AddInline(pMessage, data.m_ApplicationBuffer);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ProgressScore), sizeof(u8));
    _DDL_MatchmakeParam::Add(pMessage, data.m_MatchmakeParam);
    u64 startedTime = data.m_StartedTime;
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&startedTime), sizeof(startedTime));
    _Type_string::Add(pMessage, data.m_UserPassword);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_GameMode), sizeof(u32));
    _Type_string::Add(pMessage, data.m_Description);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_MinParticipants), sizeof(u16));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_MaxParticipants), sizeof(u16));
    if (!isWithoutHeader) {
        if (data.m_StructureVersion >= 1) {
            pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_MatchmakeSystemType), sizeof(u32));
            pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ParticipationPolicy), sizeof(u32));
            pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_PolicyArgument), sizeof(u32));
        }
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}

} // namespace nex
} // namespace nn
