// The Thumb part of AcNpcSpShop (the start of the initialization: the home unit).
#include "Ac/dAcNpcSpShop.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "netgame/netgame_Api.h"
#include "Other/dProcMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// 0x00106C11
bool AcNpcSpShop::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    m_HomeZ = 0;
    m_HomeX = 0;
    if (GetIndex() == PROC_AC_NPC_SP_SHOP_GARDENING && Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_2, 0)) {
        SetPositionToUnit(m_HomeX, m_HomeZ);
    } else if (GetIndex() == PROC_AC_NPC_SP_SHOP_REMAKE) {
        if (GetGardenPlus()->data.townData.shops.unk_0x13428.IsRemakeUnlocked()) {
            if (Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_2, 0)) {
                SetPositionToUnit(m_HomeX, m_HomeZ);
            }
        } else if (Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_3, 0)) {
            SetPositionToUnit(m_HomeX, m_HomeZ);
        }
    } else if (GetIndex() == PROC_AC_NPC_SP_SHOP_MAMEKICHI && stage::GetCurrent() == stage::NAME_RECYCLE_SHOP) {
        if (Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_4, 0)) {
            SetPositionToUnit(m_HomeX, m_HomeZ);
        }
    } else if ((netgame::IsMultiPlayer() && Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME_MULTIPLAYER, 0)) ||
               Func3007BC(&m_HomeX, &m_HomeZ, UNIT_KIND_HOME, 0)) {
        SetPositionToUnit(m_HomeX, m_HomeZ);
    }
    return true;
}
