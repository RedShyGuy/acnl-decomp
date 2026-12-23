#include "nn/nex/nex_CreateMatchmakeSessionParam.h"

namespace nn {
namespace nex {
// 0x003BCBF0
nn::nex::CreateMatchmakeSessionParam::CreateMatchmakeSessionParam()
{
    m_SourceMatchmakeSession = MatchmakeSession();
    m_AdditionalParticipants = qList<u32>();
    m_GatheringIdForParticipationCheck = 0;
    m_CreateMatchmakeSessionOption = 0;
    m_JoinMessage = String();
    m_ParticipationCount = 1;
}

} // namespace nex
} // namespace nn
