#include "Bs/dBsMenuMain.h"
#include "ftr/dFtrApi.h"
#include "Camera/camera_Api.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuEdit.h"
#include "Bs/dBsMenuItem.h"
#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMap.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsMenuRoomLightSwitch.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "demo/demo_Api.h"
#include "Item/dItemExtern.h"
#include "netgame/dGateMgr.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "Other/dComDialogA.h"
#include "script/dSys2DDialogTextLabel.h"
#include "stage/stage_Api.h"
#include "sys/dSwkbd.h"

namespace {
// BsMenuMgr::m_Unknown0x42: the filter is wanted (1) / not wanted any more (0, 3)
const u8 FILTER_REQUEST_NONE = 0;
const u8 FILTER_REQUEST_IN = 1;
const u8 FILTER_REQUEST_OUT = 3;
// the requests of the item tab (BsMenuMgr::s_Unknown950D27)
const u8 ITEM_REQUEST_LETTER = 1;
const u8 ITEM_REQUEST_WRAPPING = 2;
const u8 ITEM_REQUEST_LETTER_WRITE = 4;
const u8 ITEM_REQUEST_BACK_ITEM = 5;
const u8 ITEM_REQUEST_BACK_ITEM_AND_LETTER = 6;
// the requests of the design tab (BsMenuMgr::s_Unknown950D26; DESIGN waits until the editor has closed)
const u8 DESIGN_REQUEST_EDIT = 1;
const u8 DESIGN_REQUEST_DESIGN = 2;
// the demo orders of the save
const demo::OrderID ORDER_10 = static_cast<demo::OrderID>(10);
const demo::OrderID ORDER_14 = static_cast<demo::OrderID>(14);
// the save orders that are tried
const s32 SAVE_RETRIES = 5;
// the pattern type of the editor opened from the design tab
const u32 EDIT_PATTERN_TYPE = 9;

// the menu out and the background of the filter when the reaction or the chat menu is open
DECOMP_ALWAYS_INLINE bool CloseTalkMenus(BsMenuMgr* mgr)
{
    if (mgr->m_pBsMenuReaction != NULL || mgr->m_pBsMenuChat != NULL) {
        BsMenuTab::s_Flags |= BsMenuTab::MENU_OUT;
        mgr->m_pBsMenuTab->m_CurrentTab = BsMenuTab::TAB_BACK;
        return true;
    }
    return false;
}
} // namespace

// 0x0084C118
const BsMenuMain::Info BsMenuMain::s_StateInfos[21] = {
    {"SelectWait", &BsMenuMain::Trans_SelectWait, &BsMenuMain::State_SelectWait},
    {"RequestSaveDemo", &BsMenuMain::Trans_RequestSaveDemo, &BsMenuMain::State_RequestSaveDemo},
    {"Filter In", &BsMenuMain::Trans_FilterIn, &BsMenuMain::State_FilterIn},
    {"Filter Out", &BsMenuMain::Trans_FilterOut, &BsMenuMain::State_FilterOut},
    {"Save", &BsMenuMain::Trans_Save, &BsMenuMain::State_Save},
    {"待機", &BsMenuMain::Trans_Wait, &BsMenuMain::State_Wait},
    {"待機", &BsMenuMain::Trans_WaitObject, &BsMenuMain::State_WaitObject},
    {"EditOpen", &BsMenuMain::Trans_EditOpen, &BsMenuMain::State_EditOpen},
    {"design Open", &BsMenuMain::Trans_DesignOpen, &BsMenuMain::State_DesignOpen},
    {"letter Open", &BsMenuMain::Trans_LetterOpen, &BsMenuMain::State_LetterOpen},
    {"wrapping Open", &BsMenuMain::Trans_WrappingOpen, &BsMenuMain::State_WrappingOpen},
    {"letter Address", &BsMenuMain::Trans_LetterAddress, &BsMenuMain::State_LetterAddress},
    {"letter Write", &BsMenuMain::Trans_LetterWrite, &BsMenuMain::State_LetterWrite},
    {"back item", &BsMenuMain::Trans_BackItem, &BsMenuMain::State_BackItem},
    {"back item & letter", &BsMenuMain::Trans_BackItemAndLetter, &BsMenuMain::State_BackItemAndLetter},
    {"倉庫IN", &BsMenuMain::Trans_StorageIn, &BsMenuMain::State_StorageIn},
    {"倉庫", &BsMenuMain::Trans_Storage, &BsMenuMain::State_Storage},
    {"家具配置IN", &BsMenuMain::Trans_FurnitureArrangeIn, &BsMenuMain::State_FurnitureArrangeIn},
    {"家具配置", &BsMenuMain::Trans_FurnitureArrange, &BsMenuMain::State_FurnitureArrange},
    {"家具配置メッセージIN", &BsMenuMain::Trans_FurnitureArrangeMessageIn, &BsMenuMain::State_FurnitureArrangeMessageIn},
    {"家具配置メッセージ", &BsMenuMain::Trans_FurnitureArrangeMessage, &BsMenuMain::State_FurnitureArrangeMessage},
};

// 0x007EC244
template oml::framework::Process* oml::framework::Process::Create<BsMenuMain>();

// 0x001A0514 (name is ours)
void BsMenuMain::UpdateFilter()
{
    const u8 request = BsMenuMgr::s_pInstance->m_Unknown0x42;
    if (BsMenuMgr::IsDemoRunning()) {
        m_IsDemo = true;
    } else if (m_IsDemo == true) {
        m_IsDemoEnded = true;
        m_IsDemo = false;
    }
    if (request == FILTER_REQUEST_IN || m_IsDemo == true) {
        if (!m_IsFiltered) {
            m_IsFiltered = true;
            Change(&BsMenuMain::State_FilterIn);
        }
        return;
    }
    if ((m_IsDemoEnded == true && (request == FILTER_REQUEST_OUT || request == FILTER_REQUEST_NONE)) ||
        request == FILTER_REQUEST_OUT) {
        if (m_IsFiltered == true) {
            m_IsFiltered = false;
            m_IsDemoEnded = false;
            m_IsTopTabOut = !BsMenuMgr::CanOpenMenuThink();
            Change(&BsMenuMain::State_FilterOut);
        }
        return;
    }
    // the top tabs follow whether a menu may be opened
    if (stage::GetNext() != stage::NAME_NONE) {
        return;
    }
    if (::state::Mode<BsMenuMain>::GetState() == &BsMenuMain::State_FilterOut || ::state::Mode<BsMenuMain>::GetState() == &BsMenuMain::State_FilterIn) {
        return;
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent())) {
        return;
    }
    if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent()) || m_IsDemo ||
        request != FILTER_REQUEST_NONE) {
        return;
    }
    BsMenuTab* tab;
    if (BsMenuMgr::CanOpenMenuThink()) {
        if (m_IsTopTabOut != true) {
            return;
        }
        tab = BsMenuMgr::s_pInstance->m_pBsMenuTab;
        if (tab->m_AnimatingOutLower || tab->m_AnimatingLower) {
            return;
        }
        if (!tab->m_ButtonControl2.IsSelectOkDone() && !tab->m_ButtonControl2.IsSelectOkOngoing() &&
            BsMenuMgr::Func6D3334()) {
            BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_TOP_TAB_IN;
        }
        m_IsTopTabOut = false;
    } else {
        if (m_IsTopTabOut) {
            return;
        }
        tab = BsMenuMgr::s_pInstance->m_pBsMenuTab;
        if (tab->m_AnimatingLower) {
            return;
        }
        if (!tab->m_ButtonControl2.IsSelectOkDone() && !tab->m_ButtonControl2.IsSelectOkOngoing() &&
            BsMenuMgr::Func6D3334()) {
            BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_TOP_TAB_OUT;
        }
        m_IsTopTabOut = true;
    }
}

// 0x001A07B4 家具配置
void BsMenuMain::State_FurnitureArrange()
{
    if (m_IsSubMenuStarted) {
        // the house editor of the module has ended
        if (g_pModuleIndoor8E30C == NULL) {
            m_IsFurnitureArrange = false;
            m_IsSubMenuStarted = false;
            camera::EndState25();
            Change(&BsMenuMain::State_FilterOut);
        }
    } else if (g_pModuleIndoor8E30C != NULL) {
        m_IsSubMenuStarted = true;
    }
}

// 0x001A0814 待機
void BsMenuMain::State_Wait()
{
    // empty (in the original too)
}

// 0x001A0818 Save
void BsMenuMain::State_Save()
{
    if (!demo::CheckOrder(ORDER_14, false)) {
        m_IsSaving = false;
        Change(&BsMenuMain::State_FilterOut);
    }
}

// 0x001A0854 家具配置
void BsMenuMain::Trans_FurnitureArrange()
{
    m_IsSubMenuStarted = false;
}

// 0x001A0860 待機
void BsMenuMain::Trans_Wait()
{
    // empty (in the original too)
}

// 0x001A0864 Save
void BsMenuMain::Trans_Save()
{
    // empty (in the original too)
}

// 0x001A0868 家具配置IN
void BsMenuMain::State_FurnitureArrangeIn()
{
    if (BsMenuMgr::s_pInstance->m_pRoomMgr != NULL || !BsMenuMgr::IsIdle()) {
        return;
    }
    if (m_IsEditorNg) {
        Change(&BsMenuMain::State_FurnitureArrangeMessageIn);
        return;
    }
    BsMenuMgr::s_RoomMgrState = 1;
    if (BsMenuMgr::OpenInteriorEditor()) {
        BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_1) | BsMenuTab::FLAG_MAP_2;
        Change(&BsMenuMain::State_FurnitureArrange);
    }
}

// 0x001A0908 letter Open
void BsMenuMain::State_LetterOpen()
{
    if (BsMenuMgr::IsIdle()) {
        BsMenuMgr::CreateMenuProcess(BsMenuMgr::MENU_LETTER_MGR, 1);
        BsMenuMgr::s_Unknown950D27 = 0;
        Change(&BsMenuMain::State_SelectWait);
    }
}

// 0x001A0950 SelectWait
void BsMenuMain::State_SelectWait()
{
    if (!m_IsBusy && BsMenuMgr::s_pInstance->IsPressed(BsMenuMgr::INPUT_START)) {
        Change(&BsMenuMain::State_RequestSaveDemo);
    }
}

// 0x001A0998 家具配置IN
void BsMenuMain::Trans_FurnitureArrangeIn()
{
    m_IsBusy = true;
    m_IsFurnitureArrange = true;
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    if (mgr->m_pRoomMgr != NULL) {
        BsMenuMgr::s_RoomMgrState = 0;
    }
    if (CloseTalkMenus(mgr)) {
        BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_TAB_OUT;
}

// 0x001A0A28 letter Open
void BsMenuMain::Trans_LetterOpen()
{
    // empty (in the original too)
}

// 0x001A0A2C SelectWait
void BsMenuMain::Trans_SelectWait()
{
    m_IsBusy = false;
}

// 0x001A0A38 (name is ours)
void BsMenuMain::UpdateRequests()
{
    switch (BsMenuMgr::s_pInstance->m_pBsMenuTab->m_CurrentTab) {
    case BsMenuTab::TAB_DESIGN:
        switch (BsMenuMgr::s_Unknown950D26) {
        case DESIGN_REQUEST_EDIT:
            Change(&BsMenuMain::State_EditOpen);
            break;
        case DESIGN_REQUEST_DESIGN:
            if (BsMenuEdit::s_Settings.isOpen == false) {
                Change(&BsMenuMain::State_DesignOpen);
            }
            break;
        }
        break;
    case BsMenuTab::TAB_ITEM:
        switch (BsMenuMgr::s_Unknown950D27) {
        case ITEM_REQUEST_LETTER:
            Change(&BsMenuMain::State_LetterOpen);
            break;
        case ITEM_REQUEST_WRAPPING:
            Change(&BsMenuMain::State_WrappingOpen);
            break;
        case ITEM_REQUEST_LETTER_WRITE:
            Change(&BsMenuMain::State_LetterWrite);
            break;
        case ITEM_REQUEST_BACK_ITEM:
            Change(&BsMenuMain::State_BackItem);
            break;
        case ITEM_REQUEST_BACK_ITEM_AND_LETTER:
            if (!m_IsSubMenuStarted) {
                Change(&BsMenuMain::State_BackItemAndLetter);
            }
            break;
        }
        break;
    }
    // the room menu: the chosen button opens its menu
    BsMenuRoomLightSwitch* room = BsMenuRoomLightSwitch::s_pInstance;
    if (room != NULL && room->IsDecided() && ::state::Mode<BsMenuMain>::GetState() == &BsMenuMain::State_SelectWait) {
        if (room->m_Selected != BsMenuRoomLightSwitch::RoomButton::KIND_SECRET_STORAGE) {
            m_IsEditorNg = room->m_IsEditorNg;
            Change(&BsMenuMain::State_FurnitureArrangeIn);
        } else {
            Change(&BsMenuMain::State_StorageIn);
        }
    }
}

// 0x001A0C3C Filter In
void BsMenuMain::State_FilterIn()
{
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    if (mgr->m_pBsMenuMap == NULL && mgr->m_pRoomMgr == NULL && BsMenuMgr::IsIdle()) {
        if (m_IsSaving == true) {
            Change(&BsMenuMain::State_Save);
        } else {
            Change(&BsMenuMain::State_Wait);
        }
    }
}

// 0x001A0CAC back item
void BsMenuMain::State_BackItem()
{
    if (BsMenuMgr::IsIdle()) {
        BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
        BsMenuMgr::CreateMenuProcess(BsMenuMgr::MENU_ITEM, 1);
        BsMenuMgr::s_Unknown950D27 = 0;
        Change(&BsMenuMain::State_SelectWait);
    }
}

// 0x001A0D04 Filter In
void BsMenuMain::Trans_FilterIn()
{
    m_IsBusy = true;
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    if (mgr->m_pBsMenuMap != NULL) {
        BsMenuMgr::s_Unknown950D25 = 0;
    } else {
        BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_2) | BsMenuTab::FLAG_MAP_4;
    }
    if (mgr->m_pRoomMgr != NULL) {
        BsMenuMgr::s_RoomMgrState = 0;
    }
    BsMenuBg* bg = BsMenuBg::s_pInstance;
    if (CloseTalkMenus(mgr) || m_IsBgChangeWanted) {
        bg->ChangeBg(BsMenuTab::TAB_BACK);
    }
    m_IsBgChangeWanted = false;
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_TAB_OUT;
}

// 0x001A0DD4 back item
void BsMenuMain::Trans_BackItem()
{
    BsMenuMgr::s_DisabledPocketSlots = 0;
}

// 0x001A0DE8 Filter Out
void BsMenuMain::State_FilterOut()
{
    m_IsBusy = false;
    Change(&BsMenuMain::State_SelectWait);
}

// 0x001A0E0C Filter Out
void BsMenuMain::Trans_FilterOut()
{
    m_IsFurnitureArrange = false;
    BsMenuMgr::s_Unknown950D25 = 1;
    BsMenuMgr::s_RoomMgrState = 1;
    if (BsMenuMgr::s_pInstance->m_pBsMenuMap != NULL && BsMenuMap::s_IsLoaded != 0) {
        BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_TAB_IN;
    } else {
        BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_MAP_SYNC;
    }
}

// 0x001A0E74 (name is ours)
void BsMenuMain::Reset()
{
    m_IsBusy = false;
    m_IsSaving = false;
    m_IsFiltered = false;
    m_IsDemo = false;
    m_IsDemoEnded = false;
    m_IsTopTabOut = false;
    m_IsSubMenuStarted = false;
    Change(&BsMenuMain::State_SelectWait);
}

// 0x001A0EB0 letter Write
void BsMenuMain::State_LetterWrite()
{
    if (BsMenuLetterMgr::s_pInstance != NULL) {
        BsMenuMgr::s_Unknown950D27 = 0;
        Change(&BsMenuMain::State_SelectWait);
        return;
    }
    BsMenuMgr::OpenLetterMgr();
}

// 0x001A0EF8 design Open
void BsMenuMain::State_DesignOpen()
{
    if (BsMenuMgr::IsIdle()) {
        BsMenuMgr::CreateMenuProcess(BsMenuMgr::MENU_MY_DESIGN, 1);
        BsMenuMgr::s_Unknown950D26 = 0;
        Change(&BsMenuMain::State_SelectWait);
    }
}

// 0x001A0F40 倉庫
void BsMenuMain::State_Storage()
{
    if (BsMenuMgr::IsIdle()) {
        Change(&BsMenuMain::State_FilterOut);
    }
}

// 0x001A0F6C letter Write
void BsMenuMain::Trans_LetterWrite()
{
    // empty (in the original too)
}

// 0x001A0F70 design Open
void BsMenuMain::Trans_DesignOpen()
{
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_MY_DESIGN_ENTER;
    BsMenuMgr::s_Unknown950D26 = 0;
}

// 0x001A0F94 倉庫
void BsMenuMain::Trans_Storage()
{
    // empty (in the original too)
}

// 0x001A0F98 家具配置メッセージ
void BsMenuMain::State_FurnitureArrangeMessage()
{
    if (BsCommonDialog::GetInstance() == NULL) {
        Change(&BsMenuMain::State_FilterOut);
    }
}

// 0x001A0FC4 家具配置メッセージ
void BsMenuMain::Trans_FurnitureArrangeMessage()
{
    // empty (in the original too)
}

// 0x001A0FC8 倉庫IN
void BsMenuMain::State_StorageIn()
{
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    if (mgr->m_pBsMenuMap == NULL && mgr->m_pRoomMgr == NULL && BsMenuMgr::IsIdle() && BsMenuMgr::OpenChest1()) {
        Change(&BsMenuMain::State_Storage);
    }
}

// 0x001A1020 倉庫IN
void BsMenuMain::Trans_StorageIn()
{
    m_IsBusy = true;
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    if (mgr->m_pBsMenuMap != NULL) {
        BsMenuMgr::s_Unknown950D25 = 0;
    } else {
        BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_2) | BsMenuTab::FLAG_MAP_4;
    }
    if (mgr->m_pRoomMgr != NULL) {
        BsMenuMgr::s_RoomMgrState = 0;
    }
    if (CloseTalkMenus(mgr)) {
        BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    }
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_TAB_OUT;
}

// 0x001A10D0 家具配置メッセージIN
void BsMenuMain::State_FurnitureArrangeMessageIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuMain::State_FurnitureArrangeMessage);
    }
}

// 0x001A10FC letter Address
void BsMenuMain::State_LetterAddress()
{
    // empty (in the original too)
}

// 0x001A1100 家具配置メッセージIN
void BsMenuMain::Trans_FurnitureArrangeMessageIn()
{
    // why the house editor cannot be used now
    DialogTextRequest request;
    request.Clear();
    const bool isGateClosed =
        netgame::NetGameMgr::s_pInstance->m_GateMgr.IsClosed(netgame::GateMgr::FLAG_TRAIN_STATION);
    if (stage::IsOwnHouseRoom(stage::GetCurrent())) {
        if (netgame::IsMultiplePlayer() || ftr::IsArrangeDisabled()) {
            request.index = SYS_2D_DIALOG_TEXT_FURNITURE_VISITOR;
        } else {
            request.index = isGateClosed ? SYS_2D_DIALOG_TEXT_FURNITURE_ONLINE : SYS_2D_DIALOG_TEXT_FURNITURE_GATE_OPEN;
        }
    } else if (netgame::IsMultiplePlayer()) {
        request.index = SYS_2D_DIALOG_TEXT_EXHIBITS_VISITOR;
    } else {
        request.index = isGateClosed ? SYS_2D_DIALOG_TEXT_EXHIBITS_ONLINE : SYS_2D_DIALOG_TEXT_EXHIBITS_GATE_OPEN;
    }
    g_DialogTextRequest = request;
    BsMenuMgr::Func6D406C(false);
}

// 0x001A11B8 letter Address
void BsMenuMain::Trans_LetterAddress()
{
    // empty (in the original too)
}

// 0x001A11BC 待機
void BsMenuMain::State_WaitObject()
{
    if (g_pUnknown950D9C == NULL) {
        Change(&BsMenuMain::State_SelectWait);
    }
}

// 0x001A11EC back item & letter
void BsMenuMain::State_BackItemAndLetter()
{
    if (m_IsSubMenuStarted) {
        if (BsMenuItem::s_pInstance != NULL) {
            BsMenuMgr::s_Unknown950D27 = 0;
            m_IsSubMenuStarted = false;
            Change(&BsMenuMain::State_SelectWait);
        }
        return;
    }
    if (BsMenuMgr::IsIdle()) {
        BsMenuMgr::CreateMenuProcess(BsMenuMgr::MENU_ITEM, 1);
        m_IsSubMenuStarted = true;
    }
}

// 0x001A126C EditOpen
void BsMenuMain::State_EditOpen()
{
    if (BsMenuMgr::IsIdle()) {
        BsMenuMgr::OpenEdit(BsMenuMgr::s_Unknown950DB0, EDIT_PATTERN_TYPE);
        BsMenuMgr::s_Unknown950D26 = DESIGN_REQUEST_DESIGN;
        Change(&BsMenuMain::State_SelectWait);
    }
}

// 0x001A12BC 待機
void BsMenuMain::Trans_WaitObject()
{
    // empty (in the original too)
}

// 0x001A12C0 back item & letter
void BsMenuMain::Trans_BackItemAndLetter()
{
    BsMenuMgr::s_DisabledPocketSlots = 0;
    m_IsSubMenuStarted = false;
}

// 0x001A12D8 EditOpen
void BsMenuMain::Trans_EditOpen()
{
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_MY_DESIGN_EXIT;
    BsMenuMgr::s_Unknown950D26 = 0;
}

// 0x001A12FC RequestSaveDemo
void BsMenuMain::State_RequestSaveDemo()
{
    if (demo::CheckOrder(ORDER_14, false) && !demo::CheckOrder(ORDER_10, false)) {
        Change(&BsMenuMain::State_SelectWait);
        return;
    }
    if (g_pUnknown950D9C != NULL) {
        g_pUnknown950D9C->invoke();
        Change(&BsMenuMain::State_WaitObject);
        return;
    }
    if (demo::CheckOrder(ORDER_10, false)) {
        m_IsSaving = true;
        Change(&BsMenuMain::State_FilterIn);
        return;
    }
    if (m_SaveRetries > 0) {
        m_SaveRetries--;
        demo::MakeOrderSave();
        return;
    }
    Change(&BsMenuMain::State_SelectWait);
}

// 0x001A13B0 RequestSaveDemo
void BsMenuMain::Trans_RequestSaveDemo()
{
    m_SaveRetries = SAVE_RETRIES;
    BsMenuMgr* mgr = BsMenuMgr::s_pInstance;
    if (mgr->m_pBsMenuReaction != NULL || mgr->m_pBsMenuChat != NULL) {
        m_IsBgChangeWanted = true;
    }
}

// 0x001A13E0 wrapping Open
void BsMenuMain::State_WrappingOpen()
{
    if (BsMenuMgr::IsIdle()) {
        BsMenuMgr::Func6D3D90(BsMenuMgr::s_DisabledPocketSlots, BsMenuMgr::MENU_ITEM_SELECT_WRAP,
                              BsMenuMgr::s_MenuParam);
        BsMenuMgr::s_Unknown950D27 = 0;
        Change(&BsMenuMain::State_SelectWait);
    }
}

// 0x001A1444 wrapping Open
void BsMenuMain::Trans_WrappingOpen()
{
    // empty (in the original too)
}

// 0x001A1448 slot 0x30
oml::framework::Result BsMenuMain::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001A1450 slot 0x0C
oml::framework::Result BsMenuMain::Initialize()
{
    if (BsMenuMgr::Get() == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    m_IsBusy = false;
    m_IsSaving = false;
    m_IsFiltered = false;
    m_IsDemo = false;
    m_IsDemoEnded = false;
    m_IsTopTabOut = false;
    m_IsSubMenuStarted = false;
    sys::InitSetting();
    Start("BsMenuMain", s_StateInfos, 21);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001A1514 slot 0x24
oml::framework::Result BsMenuMain::Calc()
{
    UpdateFilter();
    UpdateRequests();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001A15B4 slot 0x18
oml::framework::Result BsMenuMain::Finalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001A15BC
BsMenuMain::BsMenuMain()
    : m_IsBusy(false), m_IsSaving(false), m_IsDemo(false), m_IsDemoEnded(false), m_IsFiltered(false),
      m_IsTopTabOut(false), m_IsSubMenuStarted(false), m_IsEditorNg(false), m_IsFurnitureArrange(false),
      m_IsBgChangeWanted(false), m_SaveRetries(0)
{
}

// 0x00522188 slot 0x00
// 0x001A1638 (deleting dtor)
// 0x0077562C (thunk)
// 0x00775618 (deleting thunk)
BsMenuMain::~BsMenuMain()
{
    // empty (in the original too)
}
