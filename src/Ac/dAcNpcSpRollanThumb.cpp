// The Thumb part of AcNpcSpRollan (Saharah): the steps of the initialization and the finalization.
#include "Ac/dAcNpcSpRollan.h"
#include "Bs/dBsCockroachMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvProcExtern.h"

// 0x0010A045
bool AcNpcSpRollan::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        // (no cockroaches in the house of the player while she is there)
        BsCockroachMgr::s_Unknown94FE3C = 1;
    }
    return true;
}

// 0x0010A019
oml::framework::Result AcNpcSpRollan::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x0010A06D
oml::framework::Result AcNpcSpRollan::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    if (!Func2FC0D0()->isSaharahRedecorating) {
        Func2FC0D0()->isSaharahWaiting = false;
        g_Byte0x951155 = 0;
    }
    if (BsNpcMgr::s_pInstance->m_GuardOwner == this) {
        BsNpcMgr::s_pInstance->ReleaseGuardOwner(this);
    }
    return oml::framework::RESULT_SUCCESS;
}
