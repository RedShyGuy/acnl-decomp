// The Thumb part of AcNpcSpResetsan (Mr. Resetti): the steps of the initialization and the finalization.
#include "Ac/dAcNpcSpResetsan.h"
#include "Bs/dBsNpcMgr.h"

// (read only by Calc; a constant of the read-only data of the original that GCC would fold in the same file)
// 0x008822A0
const s32 AcNpcSpResetsan::s_PlSelectFadeFrames = 15;

// 0x0010B071
bool AcNpcSpResetsan::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    m_Recept.m_Unknown27D = BsNpcMgr::s_State.unk02;
    return true;
}

// 0x0010B045
oml::framework::Result AcNpcSpResetsan::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x0010B091
oml::framework::Result AcNpcSpResetsan::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    ClearSaveDelegate();
    ClearTabDelegate();
    ClearPlayerFlag();
    ClearStrcFlag();
    ClearDemoFlag();
    BsNpcMgr::ClearUnknown951180(this);
    return oml::framework::RESULT_SUCCESS;
}
