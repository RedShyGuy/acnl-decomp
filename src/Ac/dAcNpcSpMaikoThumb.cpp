// The Thumb part of AcNpcSpMaiko (Katie): the steps of the initialization and the finalization.
#include "Ac/dAcNpcSpMaiko.h"
#include "Bs/dBsGeneralObj.h"
#include "Bs/dBsNpcMgr.h"
#include "netgame/netgame_Api.h"
#include "Other/dHeapInit.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvProcExtern.h"

// 0x001098AD
bool AcNpcSpMaiko::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    return true;
}

// 0x00109825
oml::framework::Result AcNpcSpMaiko::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (m_pTicket == NULL) {
        const BsGeneralObj::Param param(HeapInit::s_pStageHeap, "Other/ticket.bcres", NULL, 0);
        m_pTicket = static_cast<BsGeneralObj*>(BsGeneralObj::Create(this, &param, NULL, NULL));
        if (m_pTicket != NULL) {
            m_pTicket->m_IsVisible = false;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00109791
bool AcNpcSpMaiko::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    if (stage::GetCurrent() == stage::NAME_STATION) {
        m_Unknown2520 = true;
        m_IsFollowing = true;
        ChangeState(STATE_STATION_WALK);
    } else if (Func2FC0D0()->isMaikoFollowing) {
        // she followed the player through the change of the stage
        if (stage::GetPrevious() == stage::NAME_STATION) {
            m_Unknown2520 = true;
            WalkToDemoStructure();
            m_Action.RequestState27(0);
            ChangeState(STATE_UNKNOWN_5);
        }
    } else {
        ChangeState(STATE_WANDER);
    }
    s_pInstance = this;
    Func3040C0(true);
    m_Flags.Set(28, true);
    m_Flags.Set(30, true);
    return true;
}

// 0x001098BD
oml::framework::Result AcNpcSpMaiko::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    if (netgame::IsMultiPlayer()) {
        Func2FC0D0()->isMaikoFollowing = false;
    } else {
        Func2FC0D0()->isMaikoFollowing = m_IsFollowing;
    }
    if (BsNpcMgr::s_pInstance->m_GuardOwner == this) {
        BsNpcMgr::s_pInstance->ReleaseGuardOwner(this);
        g_Byte0x951155 = 0;
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}
