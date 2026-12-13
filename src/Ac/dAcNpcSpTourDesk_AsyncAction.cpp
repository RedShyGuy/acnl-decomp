// The check of the talk of Leilani that ends the tour in a random match (AcNpcSpTourDesk::AsyncAction).
#include "Ac/dAcNpcSpTourDesk.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dIslandMgr.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"

// 0x00282F8C
bool AcNpcSpTourDesk::AsyncAction::invoke()
{
    switch (m_Step) {
    case 0:
        if (netgame::g_TourStatus.state == netgame::TourStatus::STATE_TOUR) {
            AssistPacketData data;
            data.kind = AssistPacketData::KIND_END_TOUR;
            SendAssistPacket(netgame::PLAYER_NO_TARGET_ALL, data);
        }
        m_Timer = 0;
        m_Step++;
        break;
    case 1: {
        netgame::IslandMgr& island = netgame::NetGameMgr::s_pInstance->m_IslandMgr;
        if (m_Timer < 120) {
            m_Timer++;
            break;
        }
        if (!island.CanRetireRandomMatch()) {
            break;
        }
        m_Result = island.RequestRandomMatchSeeOff();
        m_Step++;
        break;
    }
    case 2: {
        netgame::IslandMgr& island = netgame::NetGameMgr::s_pInstance->m_IslandMgr;
        if (!m_Result) {
            return true;
        }
        const s32 result = island.GetRetireLockResult();
        if (result < 0) {
            m_Result = false;
            return true;
        }
        if (result == 0) {
            break;
        }
        if (netgame::GetPlayerCount() <= 1) {
            m_Result = true;
            return true;
        }
        if (!netgame::IsHost()) {
            island.ConfirmLeaveSelf();
        }
        netgame::RequestCloseGateRandomMatch(netgame::GateMgr::FLAG_RANDOM_MATCH_PLAYER_LEAVING);
        m_Step++;
        break;
    }
    case 3:
        if (netgame::NetGameMgr::s_pInstance->m_IslandMgr.IsRetiringRandomMatch()) {
            m_Result = true;
            return true;
        }
        break;
    }
    return false;
}
