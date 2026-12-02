#include "Bs/dBsMenuRoomMgr.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsMenuModelHomeBoard.h"
#include "Bs/dBsMenuRoomLightSwitch.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dProcMgr.h"

// 0x00951038
BsMenuRoomMgr* BsMenuRoomMgr::s_pInstance;

// 0x00853F38
const BsMenuRoomMgr::Info BsMenuRoomMgr::s_StateInfos[2] = {
    {"待ち", &BsMenuRoomMgr::Trans_Wait, &BsMenuRoomMgr::State_Wait},
    {"終了", &BsMenuRoomMgr::Trans_End, &BsMenuRoomMgr::State_End},
};

// 0x007EE094
template oml::framework::Process* oml::framework::Process::Create<BsMenuRoomMgr>();

// 0x002253A0 (name from the table)
void BsMenuRoomMgr::State_End()
{
    // empty (in the original too)
}

// 0x002253A4 (name from the table)
void BsMenuRoomMgr::Trans_End()
{
    // empty (in the original too)
}

// 0x002253A8 (name from the table)
void BsMenuRoomMgr::State_Wait()
{
    if (m_IsDone == 1) {
        StopSelf();
        ChangeInline(&BsMenuRoomMgr::State_End);
    } else if (BsMenuMgr::s_RoomMgrKind == KIND_CAMPER && m_IsCloseRequested != 0 && g_pModuleIndoor8E300 == NULL) {
        // the menu of the RV is gone
        StopSelf();
        ChangeInline(&BsMenuRoomMgr::State_End);
    }
}

// 0x00225620 (name from the table)
void BsMenuRoomMgr::Trans_Wait()
{
    // empty (in the original too)
}

// 0x00225624 (name after the RTTI)
oml::framework::Result BsMenuRoomMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022562C (name after the RTTI)
oml::framework::Result BsMenuRoomMgr::Initialize()
{
    s_pInstance = this;
    switch (BsMenuMgr::s_RoomMgrKind) {
    case KIND_ROOM:
        m_pLightSwitch = static_cast<BsMenuRoomLightSwitch*>(
            ProcMgr::Create(PROC_BS_MENU_ROOM_LIGHT_SWITCH, this, 0, PROC_TYPE_BASE));
        break;
    case KIND_MODEL_HOME:
        m_pModelHomeBoard = static_cast<BsMenuModelHomeBoard*>(
            ProcMgr::Create(PROC_BS_MENU_MODEL_HOME_BOARD, this, 0, PROC_TYPE_BASE));
        break;
    case KIND_CAMPER:
        m_pCamper = static_cast<BsMenuCamper*>(ProcMgr::Create(PROC_BS_MENU_CAMPER, this, 0, PROC_TYPE_BASE));
        break;
    default:
        m_IsDone = 1;
        break;
    }
    Start("BsMenuRoomMgr", s_StateInfos, 2);
    if ((BsMenuTab::s_Flags & BsMenuTab::FLAG_MAP_1) == 0) {
        BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_1) | BsMenuTab::FLAG_MAP_2;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225798 (name after the RTTI)
oml::framework::Result BsMenuRoomMgr::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225828 (name is ours)
void BsMenuRoomMgr::SetShown(s8 isShown)
{
    if (m_pLightSwitch != NULL) {
        m_pLightSwitch->m_IsVisible = isShown;
    }
}

// 0x00225838 (name after the RTTI)
oml::framework::Result BsMenuRoomMgr::Finalize()
{
    if (m_pLightSwitch != NULL) {
        m_pLightSwitch = NULL;
    }
    if (m_pModelHomeBoard != NULL) {
        m_pModelHomeBoard = NULL;
    }
    if (m_pCamper != NULL) {
        m_pCamper = NULL;
    }
    s_pInstance = NULL;
    BsMenuMgr::s_RoomMgrKind = KIND_NONE;
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_2) | BsMenuTab::FLAG_MAP_4;
    BsMenuMgr::s_pInstance->m_pRoomMgr = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002258A8 (name is ours)
void BsMenuRoomMgr::Close()
{
    if (m_pLightSwitch != NULL) {
        if (m_pLightSwitch->state::Mode<BsMenuRoomLightSwitch>::GetState() != &BsMenuRoomLightSwitch::State_Out) {
            m_pLightSwitch->ChangeInline(&BsMenuRoomLightSwitch::State_Out);
        }
    } else if (m_pModelHomeBoard != NULL) {
        m_pModelHomeBoard->Close();
    } else if (m_pCamper == NULL) {
        m_IsDone = 1;
    } else if (m_pCamper->state::Mode<BsMenuCamper>::GetState() != &BsMenuCamper::State_Out) {
        m_pCamper->m_IsCloseRequested = 1;
        m_pCamper->ChangeInline(&BsMenuCamper::State_Out);
    }
    m_IsCloseRequested = 1;
}

BsMenuRoomMgr::BsMenuRoomMgr()
    : m_pLightSwitch(NULL), m_pModelHomeBoard(NULL), m_pCamper(NULL), m_IsDone(0), m_IsCloseRequested(0)
{
}

// 0x00225B94 (name after the RTTI)
// 0x00225B84 (deleting dtor)
// 0x0077570C (thunk)
// 0x007756F8 (deleting thunk)
BsMenuRoomMgr::~BsMenuRoomMgr()
{
    // empty (in the original too)
}
