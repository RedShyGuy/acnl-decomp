#include "nn/nex/nex__DDL_PlayingSession.h"
#include "nn/nex/nex_MatchmakeSession.h"

namespace nn {
namespace nex {

// 0x0072B208 (name is ours)
nn::nex::MatchmakeSession* nn::nex::_DDL_PlayingSession::GetMatchmakeSession() const
{
    Gathering* pGathering = m_Gathering.m_pObject;
    if (pGathering != NULL && pGathering->IsAKindOf(String(L"MatchmakeSession"))) {
        return static_cast<MatchmakeSession*>(m_Gathering.m_pObject);
    }
    return NULL;
}

} // namespace nex
} // namespace nn
