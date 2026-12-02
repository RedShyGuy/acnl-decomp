#include "Bs/dBsMenuMap.h"

#include "Bs/dBsMenuMapModules.h"
#include "Bs/dBsMenuMapVillage.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dProcMgr.h"
#include "stage/stage_Api.h"

// 0x00950C30
u8 BsMenuMap::s_IsLoaded;
// 0x00950C34
BsMenuMapVillage* BsMenuMap::s_pVillage;
// 0x00950C38
BsMenuMapIsland* BsMenuMap::s_pIsland;
// 0x00950C3C
BsMenuMapSelect* BsMenuMap::s_pSelect;
// 0x00950C40
BsMenuMapLobby* BsMenuMap::s_pLobby;
// 0x00950C44
BsMenuMapModelHome* BsMenuMap::s_pModelHome;
// 0x00950C48
BsMenuMapShoppingStreet* BsMenuMap::s_pShoppingStreet;
// 0x00950C4C
BsMenuMap* BsMenuMap::s_pInstance;

// 0x007F3A4C
template oml::framework::Process* oml::framework::Process::Create<BsMenuMap>();

// 0x006D1FAC (name is ours)
bool BsMenuMap::SelectByCursor(s32 group, bool isDecided)
{
    bool isSelected = false;
    switch (m_Mode) {
    case MODE_VILLAGE:
        if (s_pVillage == NULL) {
            return false;
        }
        if (!s_pVillage->m_IsReady) {
            break;
        }
        isSelected = s_pVillage->SelectByCursor(group, isDecided);
        break;
    case MODE_ISLAND:
        if (s_pIsland == NULL) {
            return false;
        }
        if (!s_pIsland->m_IsReady) {
            break;
        }
        isSelected = s_pIsland->m_Map.SelectByCursor(group, isDecided);
        break;
    case MODE_SELECT:
        if (s_pSelect == NULL) {
            return false;
        }
        if (!s_pSelect->m_IsReady) {
            break;
        }
        isSelected = s_pSelect->m_Map.SelectByCursor(group, isDecided);
        break;
    case MODE_LOBBY:
        if (s_pLobby == NULL) {
            return false;
        }
        if (!s_pLobby->m_IsReady) {
            break;
        }
        isSelected = s_pLobby->m_Map.SelectByCursor(group, isDecided);
        break;
    case MODE_MODEL_HOME:
        if (s_pModelHome == NULL) {
            return false;
        }
        if (!s_pModelHome->m_IsReady) {
            break;
        }
        isSelected = s_pModelHome->m_Map.SelectByCursor(group, isDecided);
        break;
    case MODE_SHOPPING_STREET:
        if (s_pShoppingStreet == NULL) {
            return false;
        }
        if (!s_pShoppingStreet->m_IsReady) {
            break;
        }
        isSelected = s_pShoppingStreet->m_Map.SelectByCursor(group, isDecided);
        break;
    }
    if (isSelected) {
        return isSelected;
    }
    // the map does it when it is ready (Calc)
    m_PendingGroup = group;
    m_IsSelectPending = true;
    m_PendingIsDecided = isDecided;
    return true;
}

// 0x006D213C (name after the RTTI)
oml::framework::Result BsMenuMap::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D2144 (name after the RTTI)
oml::framework::Result BsMenuMap::Initialize()
{
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) || stage == stage::NAME_AMIIBO_CAMERA ||
        stage == stage::NAME_OFFICE || stage == stage::NAME_STATION_PROLOGUE_DEMO) {
        if (s_pVillage == NULL) {
            s_pVillage =
                static_cast<BsMenuMapVillage*>(ProcMgr::Create(PROC_BS_MENU_MAP_VILLAGE, this, 1, PROC_TYPE_BASE));
            s_IsLoaded = 0;
            m_Mode = MODE_VILLAGE;
        }
    } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        if (s_pIsland == NULL) {
            s_pIsland = static_cast<BsMenuMapIsland*>(ProcMgr::Create(PROC_BS_MENU_MAP_ISLAND, this, 1, PROC_TYPE_BASE));
            s_IsLoaded = 0;
            m_Mode = MODE_ISLAND;
        }
    } else if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        if (s_pLobby == NULL) {
            s_pLobby = static_cast<BsMenuMapLobby*>(ProcMgr::Create(PROC_BS_MENU_MAP_LOBBY, this, 1, PROC_TYPE_BASE));
            s_IsLoaded = 0;
            m_Mode = MODE_LOBBY;
        }
    } else if (stage == stage::NAME_TRAIN) {
        if (s_pSelect == NULL) {
            s_pSelect = static_cast<BsMenuMapSelect*>(ProcMgr::Create(PROC_BS_MENU_MAP_SELECT, this, 1, PROC_TYPE_BASE));
            s_IsLoaded = 0;
            m_Mode = MODE_SELECT;
        }
    } else if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        if (s_pModelHome == NULL) {
            // (s_IsLoaded is not cleared here)
            s_pModelHome =
                static_cast<BsMenuMapModelHome*>(ProcMgr::Create(PROC_BS_MENU_MAP_MODEL_HOME, this, 1, PROC_TYPE_BASE));
            m_Mode = MODE_MODEL_HOME;
        }
    } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        if (s_pShoppingStreet == NULL) {
            s_pShoppingStreet = static_cast<BsMenuMapShoppingStreet*>(
                ProcMgr::Create(PROC_BS_MENU_MAP_SHOPPING_STREET, this, 1, PROC_TYPE_BASE));
            s_IsLoaded = 0;
            m_Mode = MODE_SHOPPING_STREET;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D2370 (name is ours)
void BsMenuMap::Close()
{
    if (s_IsLoaded == 0) {
        return;
    }
    switch (m_Mode) {
    case MODE_VILLAGE:
        if (s_pVillage != NULL) {
            s_pVillage->Close();
        }
        break;
    case MODE_ISLAND:
        if (s_pIsland != NULL) {
            s_pIsland->Close();
        }
        break;
    case MODE_SELECT:
        if (s_pSelect != NULL) {
            s_pSelect->Close();
        }
        break;
    case MODE_LOBBY:
        if (s_pLobby != NULL) {
            s_pLobby->Close();
        }
        break;
    case MODE_MODEL_HOME:
        if (s_pModelHome != NULL) {
            s_pModelHome->Close();
        }
        break;
    case MODE_SHOPPING_STREET:
        if (s_pShoppingStreet != NULL) {
            s_pShoppingStreet->Close();
        }
        break;
    }
}

// 0x006D240C (name after the RTTI)
oml::framework::Result BsMenuMap::Calc()
{
    bool isReady = false;
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    switch (m_Mode) {
    case MODE_VILLAGE:
        if (s_pVillage != NULL) {
            isReady = s_pVillage->m_IsReady;
        } else if (mgr->m_pBsMenuMap != NULL) {
            mgr->m_pBsMenuMap->StopSelf();
        }
        break;
    case MODE_ISLAND:
        if (s_pIsland != NULL) {
            isReady = s_pIsland->m_IsReady;
        } else if (mgr->m_pBsMenuMap != NULL) {
            mgr->m_pBsMenuMap->StopSelf();
        }
        break;
    case MODE_SELECT:
        if (s_pSelect != NULL) {
            isReady = s_pSelect->m_IsReady;
        } else if (mgr->m_pBsMenuMap != NULL) {
            mgr->m_pBsMenuMap->StopSelf();
        }
        break;
    case MODE_LOBBY:
        if (s_pLobby != NULL) {
            isReady = s_pLobby->m_IsReady;
        } else if (mgr->m_pBsMenuMap != NULL) {
            mgr->m_pBsMenuMap->StopSelf();
        }
        break;
    case MODE_MODEL_HOME:
        if (s_pModelHome != NULL) {
            isReady = s_pModelHome->m_IsReady;
        } else if (mgr->m_pBsMenuMap != NULL) {
            mgr->m_pBsMenuMap->StopSelf();
        }
        break;
    case MODE_SHOPPING_STREET:
        if (s_pShoppingStreet != NULL) {
            isReady = s_pShoppingStreet->m_IsReady;
        } else if (mgr->m_pBsMenuMap != NULL) {
            mgr->m_pBsMenuMap->StopSelf();
        }
        break;
    }
    if (m_IsSelectPending == true && isReady && SelectByCursor(m_PendingGroup, m_PendingIsDecided)) {
        m_IsSelectPending = false;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D2590 (name is ours)
void BsMenuMap::SetShown(s8 isShown)
{
    switch (m_Mode) {
    case MODE_VILLAGE:
        if (s_pVillage != NULL) {
            s_pVillage->m_IsShown = isShown;
        }
        break;
    case MODE_ISLAND:
        if (s_pIsland != NULL) {
            s_pIsland->m_IsShown = isShown;
        }
        break;
    case MODE_SELECT:
        if (s_pSelect != NULL) {
            s_pSelect->m_IsShown = isShown;
        }
        break;
    case MODE_LOBBY:
        if (s_pLobby != NULL) {
            s_pLobby->m_IsShown = isShown;
        }
        break;
    case MODE_MODEL_HOME:
        if (s_pModelHome != NULL) {
            s_pModelHome->m_IsShown = isShown;
        }
        break;
    case MODE_SHOPPING_STREET:
        if (s_pShoppingStreet != NULL) {
            s_pShoppingStreet->m_IsShown = isShown;
        }
        break;
    }
}

// 0x006D264C (name after the RTTI)
oml::framework::Result BsMenuMap::Finalize()
{
    switch (m_Mode) {
    case MODE_VILLAGE:
        if (s_pVillage != NULL) {
            s_pVillage->StopSelf();
        }
        break;
    case MODE_ISLAND:
        if (s_pIsland != NULL) {
            s_pIsland->StopSelf();
        }
        break;
    case MODE_SELECT:
        if (s_pSelect != NULL) {
            s_pSelect->StopSelf();
        }
        break;
    case MODE_LOBBY:
        if (s_pLobby != NULL) {
            s_pLobby->StopSelf();
        }
        break;
    case MODE_MODEL_HOME:
        if (s_pModelHome != NULL) {
            s_pModelHome->StopSelf();
        }
        break;
    case MODE_SHOPPING_STREET:
        if (s_pShoppingStreet != NULL) {
            s_pShoppingStreet->StopSelf();
        }
        break;
    }
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_2) | BsMenuTab::FLAG_MAP_4;
    BsMenuMgr::s_pInstance->m_pBsMenuMap = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D2718 (name is ours)
bool BsMenuMap::IsInDone()
{
    if (m_Mode != MODE_SELECT) {
        return true;
    }
    if (s_pSelect == NULL) {
        return false;
    }
    return s_pSelect->IsInDone();
}

// 0x006D2744 (name is ours)
void BsMenuMap::StartIn()
{
    switch (m_Mode) {
    case MODE_VILLAGE:
        s_pVillage->StartIn();
        break;
    case MODE_ISLAND:
        s_pIsland->StartIn();
        break;
    case MODE_SELECT:
        s_pSelect->StartIn();
        break;
    case MODE_LOBBY:
        s_pLobby->StartIn();
        break;
    case MODE_MODEL_HOME:
        if (s_pModelHome != NULL) {
            s_pModelHome->StartIn();
        }
        break;
    case MODE_SHOPPING_STREET:
        if (s_pShoppingStreet != NULL) {
            s_pShoppingStreet->StartIn();
        }
        break;
    }
}

BsMenuMap::BsMenuMap()
    : m_Unknown0x38(0), m_Unknown0x39(1), m_IsSelectPending(false), m_PendingIsDecided(0), m_Mode(MODE_VILLAGE),
      m_PendingGroup(0)
{
    m_Unknown0x3A[0] = 0;
    m_Unknown0x3A[1] = 0;
    m_Unknown0x3A[2] = 0;
    m_Unknown0x3A[3] = 0;
    s_pInstance = this;
}

// 0x006D27E8 (name after the RTTI)
// 0x006D27B4 (deleting dtor)
// 0x00775D7C (thunk)
// 0x00775D48 (deleting thunk)
BsMenuMap::~BsMenuMap()
{
    s_pInstance = NULL;
}
