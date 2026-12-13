// The Thumb part of AcNpcSpPreSisyo (Shrunk before Club LOL): the steps of the initialization and the finalization.
#include "Ac/dAcNpcSpPreSisyo.h"
#include "stage/stage_Api.h"

// 0x0010AF91
bool AcNpcSpPreSisyo::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    m_Flags.Set(FLAG_UNKNOWN_30, false);
    if (stage::GetCurrent() != stage::NAME_VILLAGE) {
        ChangeState(STATE_STAND);
        const Angle angle(0);
        SetReturnAngle(&angle);
    } else {
        ChangeState(STATE_WAIT_DEMO);
    }
    Func3040C0(true);
    return true;
}

// 0x0010AFE5
oml::framework::Result AcNpcSpPreSisyo::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x0010B011
bool AcNpcSpPreSisyo::StartInitialize()
{
    return AcNpcSp::StartInitialize();
}

// 0x0010B021
oml::framework::Result AcNpcSpPreSisyo::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}
