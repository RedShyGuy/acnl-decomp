#include "Bs/dBsDemoCancelMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "demo/demo_Api.h"
#include "netgame/netgame_Api.h"
#include "stage/stage_Api.h"

// 0x0094FE54
BsDemoCancelMgr* BsDemoCancelMgr::s_pInstance;

// 0x00284ECC (name is ours)
bool BsDemoCancelMgr::Activate()
{
    if (!IsActiveStage() || !demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) || m_IsActive) {
        return false;
    }
    m_IsActive = true;
    m_Time = 0;
    return true;
}

// 0x00284F3C (name is ours)
bool BsDemoCancelMgr::CancelMenu()
{
    if (BsMenuMgr::Get() != NULL) {
        return BsMenuMgr::Get()->RequestCancel();
    }
    return false;
}

// 0x00284F58 (name is ours)
bool BsDemoCancelMgr::IsActiveStage()
{
    return netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH &&
           (stage::GetCurrent() == stage::NAME_TOUR_DESK || stage::GetCurrent() == stage::NAME_LOBBY_ISLAND);
}

// 0x00284F90 slot 0x30
oml::framework::Result BsDemoCancelMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00284F98 (name is ours)
void BsDemoCancelMgr::Reset()
{
    m_IsActive = false;
    m_State = STATE_NONE;
    m_Time = 0;
}

// 0x00284FAC slot 0x0C
oml::framework::Result BsDemoCancelMgr::Initialize()
{
    if (s_pInstance == NULL) {
        s_pInstance = this;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00284FC8 slot 0x24
oml::framework::Result BsDemoCancelMgr::Calc()
{
    if (!IsActiveStage() || !m_IsActive) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (m_Time < m_Limit) {
        m_Time++;
    }
    if (BsMenuMgr::Get() == NULL || BsMenuMgr::IsAllMenusClosed()) {
        return oml::framework::RESULT_SUCCESS;
    }
    // (an open menu is cancelled)
    switch (m_State) {
    case STATE_NONE:
    case STATE_TALK:
        CancelMenu();
        break;
    case STATE_WAIT:
        if (IsTimeOver()) {
            CancelMenu();
        }
        break;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00285098 slot 0x18
oml::framework::Result BsDemoCancelMgr::Finalize()
{
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002850B0
BsDemoCancelMgr::BsDemoCancelMgr() : m_IsActive(false), m_State(STATE_NONE), m_Time(0), m_Limit(TIME_LIMIT)
{
}

// 0x002850F0 slot 0x00
// 0x002850E0 (deleting dtor)
BsDemoCancelMgr::~BsDemoCancelMgr()
{
    // (only the base is destroyed)
}
