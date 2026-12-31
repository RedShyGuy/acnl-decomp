#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex__DDL_AutoMatchmakeParam.h"

namespace nn {
namespace nex {
// 0x003B18C4 (name is ours)
void nn::nex::_DDL_AutoMatchmakeParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_AutoMatchmakeParam& data)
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
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_AutoMatchmakeOption), sizeof(u32));
    _Type_string::Add(pMessage, data.m_JoinMessage);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ParticipationCount), sizeof(u16));
    _Type_qlist<DDLClassMetaType<MatchmakeSessionSearchCriteria> >::AddInline(pMessage, data.m_SearchCriteria);
    _Type_qlist<_Type_uint32>::Add(pMessage, data.m_TargetGatherings);
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}

} // namespace nex
} // namespace nn
