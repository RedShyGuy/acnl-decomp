// The Thumb part of AcNpcSpTourDesk (Leilani): the steps of the initialization and the finalization.
#include "Ac/dAcNpcSpTourDesk.h"
#include "Bs/dBsTourMgr.h"
#include "netgame/dGameGlobals.h"
#include "netgame/netgame_Api.h"
#include "Other/dTourList.h"
#include "stage/stage_Api.h"

// 0x0010B195
bool AcNpcSpTourDesk::StartInitialize()
{
    BsTourMgr::SetState(BsTourMgr::STATE_UNKNOWN_1);
    return AcNpcSp::StartInitialize();
}

// 0x0010B149
oml::framework::Result AcNpcSpTourDesk::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        // (the result is not used)
        netgame::g_TourStatus.IsTalkRequested(netgame::GetMyPlayerNo());
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0010B0D9
bool AcNpcSpTourDesk::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    m_BodyUnknown = 4;
    const stage::Name previous = stage::GetPrevious();
    if (!netgame::IsMultiPlayer() && previous != stage::NAME_LOBBY_ISLAND) {
        netgame::g_TourStatus.ClearChoice();
    }
    m_Flags.Set(30, true);
    m_Flags.Set(9, false);
    const Angle angle(0);
    SetReturnAngle(&angle);
    TourList::createInstance(NULL);
    s_pInstance = this;
    return true;
}

// 0x0010B1AD
oml::framework::Result AcNpcSpTourDesk::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    TourList::deleteInstance();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}
