// The Thumb part of AcNpcSpHonma (Lyle): the steps of the initialization and the finalization.
#include "Ac/dAcNpcSpHonma.h"
#include "Ac/dAcNpcSpHonmaExtern.h"
#include "Ac/dAcNpcSpShop.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "field/dFdInfo.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// 0x00109719
bool AcNpcSpHonma::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    s32 x;
    s32 z;
    if (Func3007BC(&x, &z, AcNpcSpShop::UNIT_KIND_HOME_2, 0)) {
        nn::math::VEC3 position;
        FdInfo::ToCenterWorld(&position, x, z);
        const Angle angle(0);
        const math::Angle16 angle16 = {static_cast<u16>(angle.value)};
        vf_0xB8(0, &position, angle16);
    }
    return true;
}

// 0x001096ED
oml::framework::Result AcNpcSpHonma::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x00109645
bool AcNpcSpHonma::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    if (stage::GetCurrent() == stage::NAME_VILLAGE) {
        ChangeState(STATE_VISIT);
    } else {
        const SvFgName* items = GetGardenPlus()->data.townData.shops.nooksHomes.items;
        if (items != NULL && Func71F360(items)) {
            m_BodyUnknown = 4;
            const Angle angle(0);
            SetReturnAngle(&angle);
            ChangeState(STATE_DESK);
        } else {
            m_Flags.Set(2, false);
            m_Flags.Set(1, false);
            ChangeState(STATE_UNKNOWN_3);
        }
    }
    Func3040C0(true);
    m_Flags.Set(28, true);
    m_Flags.Set(30, true);
    return true;
}

// 0x0010976D
oml::framework::Result AcNpcSpHonma::UpdateFinalize()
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
