#include "Bs/dBsMenuItemSelect.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Item/dItemDragIconNode.h"
#include "Other/dControl2Button.h"
#include "Other/dTouchState.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordFix.h"
#include "sead/seadBitFlagUtil.h"
#include "Sound/dSoundLabel.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

namespace {
// the layer of the hand cursor (BsMenuMgr::m_HandGrabTimer)
const u8 HAND_GRAB_TIMER = 12;
// the frames after the change animation of the wrapped item before the menu goes
const u32 WRAP_WAIT_FRAMES = 15;
// the change animation of the wrapped icon
const s32 CHANGE_ANIMATION_WRAP = 2;
} // namespace

// 0x00950BAC
u8 BsMenuItemSelect::s_IsOpen;

// 0x0084B9F4
const BsMenuItemSelect::Info BsMenuItemSelect::s_StateInfos[9] = {
    {"In", &BsMenuItemSelect::Trans_In, &BsMenuItemSelect::State_In},
    {"Out", &BsMenuItemSelect::Trans_Out, &BsMenuItemSelect::State_Out},
    {"Btn In", &BsMenuItemSelect::Trans_ButtonIn, &BsMenuItemSelect::State_ButtonIn},
    {"Btn Out", &BsMenuItemSelect::Trans_ButtonOut, &BsMenuItemSelect::State_ButtonOut},
    {"Wait", &BsMenuItemSelect::Trans_Wait, &BsMenuItemSelect::State_Wait},
    {"error in", &BsMenuItemSelect::Trans_ErrorIn, &BsMenuItemSelect::State_ErrorIn},
    {"error wait", &BsMenuItemSelect::Trans_ErrorWait, &BsMenuItemSelect::State_ErrorWait},
    {"wrapping", &BsMenuItemSelect::Trans_Wrapping, &BsMenuItemSelect::State_Wrapping},
    {"待機", &BsMenuItemSelect::Trans_Idle, &BsMenuItemSelect::State_Idle},
};

// 0x007F0204
template oml::framework::Process* oml::framework::Process::Create<BsMenuItemSelect>();

// 0x002B012C (name from the table)
void BsMenuItemSelect::State_Idle()
{
    // empty (in the original too)
}

// 0x002B0130 (name from the table)
void BsMenuItemSelect::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002B0134 (name from the table)
void BsMenuItemSelect::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuItemSelect::State_Wait);
    }
}

// 0x002B0168 (name from the table)
void BsMenuItemSelect::Trans_ButtonIn()
{
    ControlButtonBase& buttons = m_Button.m_Control;
    buttons.StartIn();
    buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
}

// 0x002B0190 (name from the table)
void BsMenuItemSelect::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuItemSelect::State_Out);
    }
}

// 0x002B01C4 (name from the table)
void BsMenuItemSelect::Trans_ButtonOut()
{
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    if (m_NameWindow.m_IsShown) {
        m_NameWindow.Hide();
    }
    m_Button.m_Control.StartOut();
}

// 0x002B0204 (name from the table)
void BsMenuItemSelect::State_ErrorIn()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuItemSelect::State_ButtonOut);
        return;
    }
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuItemSelect::State_ErrorWait);
    }
}

// 0x002B0250 (name from the table)
void BsMenuItemSelect::Trans_ErrorIn()
{
    // the message why the items cannot be given
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[0] = m_ErrorLabel;
    g_CommonDialogArg.labels[3] = SYS_2D_UI_BUTTON_OK;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_NONE;
    g_CommonDialogArg.okSe = SE_SYS_CANCEL;
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    BsMenuMgr::Func6D406C(true);
}

// 0x002B02BC (name from the table)
void BsMenuItemSelect::State_In()
{
    if (!m_Title.IsBusy() && !m_Window.IsMoving()) {
        Change(&BsMenuItemSelect::State_ButtonIn);
    }
}

// 0x002B0300 (name from the table)
void BsMenuItemSelect::State_Wrapping()
{
    if (m_Window.GetIconNode(BsMenuMgr::s_SelectedSlot)->IsAnimationDone()) {
        if (++m_WrapTimer > WRAP_WAIT_FRAMES) {
            Change(&BsMenuItemSelect::State_ButtonOut);
        }
    }
}

// 0x002B0358 (name from the table)
void BsMenuItemSelect::Trans_In()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_ITEM);
    m_Window.RequestItemWinIn();
    m_Title.StartIn();
}

// 0x002B038C (name from the table)
void BsMenuItemSelect::Trans_Wrapping()
{
    // the chosen item is wrapped with the paper, which is used up
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName paper(*inventory->GetItem(BsMenuMgr::s_Unknown950D48, NULL));
    SvFgName item(*inventory->GetItem(BsMenuMgr::s_SelectedSlot, NULL));
    item.Wrap();
    Func2BFF98(inventory, BsMenuMgr::s_SelectedSlot, &item, 0, 1);
    Func2BFF98(inventory, BsMenuMgr::s_Unknown950D48, &SvFgName::s_Empty, 0, 1);
    m_Window.UpdateIcon(BsMenuMgr::s_Unknown950D48);
    m_Window.GetIconNode(BsMenuMgr::s_SelectedSlot)->StartChangeAnimation(CHANGE_ANIMATION_WRAP);
    m_Window.GetIconNode(BsMenuMgr::s_SelectedSlot)->m_IsActive = true;
    m_WrapTimer = 0;
}

// 0x002B0484 (name from the table)
void BsMenuItemSelect::State_ErrorWait()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuItemSelect::State_ButtonOut);
        return;
    }
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    ButtonActionControl* buttons = &m_Button.m_Control;
    buttons->UnselectCurrent();
    buttons->Reset();
    Change(&BsMenuItemSelect::State_Wait);
}

// 0x002B04F4 (name from the table)
void BsMenuItemSelect::State_Out()
{
    if (!m_Title.IsBusy() && !m_Window.IsMoving()) {
        Change(&BsMenuItemSelect::State_Idle);
        StopSelf();
    }
}

// 0x002B0544 (name from the table)
void BsMenuItemSelect::Trans_ErrorWait()
{
    // empty (in the original too)
}

// 0x002B0548 (name from the table)
void BsMenuItemSelect::Trans_Out()
{
    if (m_TitleKind != BsMenuMgr::MENU_ITEM_SELECT_WRAP) {
        BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    }
    m_Window.RequestItemWinOut();
    m_Title.StartOut();
}

// 0x002B058C (name from the table)
void BsMenuItemSelect::State_Wait()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuItemSelect::State_ButtonOut);
        return;
    }
    // the item whose name the window shows: under the hand cursor, none while touching, else the chosen one
    ButtonActionControl* control = &m_Window.m_Control;
    s32 index;
    if (BsMenuMgr::Get()->m_HandMode) {
        index = control->GetCursorHoverIndex();
    } else if (g_TouchState.isTouch) {
        index = -1;
    } else if (control->IsSelectOkDone()) {
        index = control->GetPressedIndex();
    } else if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
        index = control->GetSelectedIndex();
    } else {
        index = m_PendingNameIndex;
        if (index == -1) {
            index = m_NameIndex;
        }
    }
    if (m_NameIndex != index) {
        if (!m_NameWindow.IsWaiting()) {
            m_PendingNameIndex = index;
        } else if (m_NameWindow.m_IsShown) {
            // the window goes first
            m_PendingNameIndex = index;
            m_NameIndex = -1;
            if (index == -1) {
                m_NameWindow.Close();
            } else {
                m_NameWindow.Hide();
            }
        } else {
            m_NameIndex = index;
            m_PendingNameIndex = -1;
            if (index != -1) {
                script::WordFix<40> name;
                m_Window.GetItemName(&name, m_NameIndex);
                m_NameWindow.Open(&name, m_Window.GetIconParentPane(m_NameIndex), &VEC3_ZERO);
            }
        }
    }

    ControlButtonBase* buttons = &m_Button.m_Control;
    if (control->IsSelectOkDone()) {
        const s32 slot = control->GetPressedIndex();
        if (m_IsMulti) {
            m_Window.EndDrag();
            const bool isChosen = (m_SelectedMask & (1 << slot)) != 0;
            m_Window.GetIconNode(slot)->SetMarker(isChosen);
        } else {
            m_Window.GetIconNode(m_Selected)->m_IsActive = false;
            m_Window.EndDrag();
            m_Window.SetIconSelected(m_Selected, true);
        }
    } else if (control->IsSelectingOk()) {
        const s32 slot = control->GetSelectedIndex();
        if (m_IsMulti) {
            // an item is added to the choice or removed from it
            m_SelectedMask ^= static_cast<u16>(1 << slot);
            const bool isChosen = (m_SelectedMask & (1 << slot)) != 0;
            m_Window.GetIconNode(slot)->SetDropMarker(isChosen);
            buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, m_SelectedMask == 0);
        } else {
            if (m_Selected != -1) {
                m_Window.SetIconSelected(m_Selected, false);
            }
            m_Selected = slot;
            m_Window.GetIconNode(slot)->SetDropMarker(true);
            buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
        }
    }

    if (!buttons->IsSelectOkDone()) {
        return;
    }
    m_IsDecided = true;
    if (buttons->GetDecidedIndex() == Control2Button::BUTTON_RIGHT) {
        if (m_IsMulti) {
            if (BsMenuMgr::s_pMultiSelectCheck != NULL) {
                m_ErrorLabel = BsMenuMgr::s_pMultiSelectCheck(sead::BitFlagUtil::countOnBit(m_SelectedMask));
            }
            if (m_ErrorLabel != SYS_2D_UI_NUM) {
                Change(&BsMenuItemSelect::State_ErrorIn);
                return;
            }
            BsMenuMgr::s_PocketItemMask = m_SelectedMask;
            BsMenuMgr::CollectPocketItems();
        } else {
            BsMenuMgr::s_SelectedSlot = m_Selected;
        }
    }
    const u8 result = buttons->GetDecidedIndex();
    BsMenuMgr::s_Result = result;
    if (m_TitleKind == BsMenuMgr::MENU_ITEM_SELECT_WRAP) {
        BsMenuMgr::s_Unknown950D27 = 5;
        if (result == Control2Button::BUTTON_RIGHT) {
            Change(&BsMenuItemSelect::State_Wrapping);
            return;
        }
    }
    Change(&BsMenuItemSelect::State_ButtonOut);
}

// 0x002B0A0C (name from the table)
void BsMenuItemSelect::Trans_Wait()
{
    m_Selected = -1;
    m_NameIndex = -1;
    m_PendingNameIndex = -1;
    m_ErrorLabel = SYS_2D_UI_NUM;
    m_IsDecided = false;
}

// 0x002B0A38 (name after the RTTI)
oml::framework::Result BsMenuItemSelect::Draw()
{
    m_Window.Draw();
    m_NameWindow.Draw();
    m_Title.Draw();
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B0A74 (name after the RTTI)
oml::framework::Result BsMenuItemSelect::Initialize()
{
    bool isRead = m_NameWindow.ReadArchive();
    if (!(isRead &= m_Window.ReadArchives(ItemDragWindow::KIND_SELECT))) {
        return oml::framework::RESULT_RETRY;
    }
    if (!(isRead &= m_Button.ReadArchive())) {
        return oml::framework::RESULT_RETRY;
    }
    if (!(m_Title.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Window.Setup(ItemDragWindow::KIND_SELECT, m_IsMulti)) {
        return oml::framework::RESULT_RETRY;
    }
    m_Window.m_Control.m_IsDragEnabled = false;
    m_NameWindow.Setup(NULL);
    m_Title.Setup();
    m_Button.Setup();
    Control2Button& buttons = m_Button.m_Control;
    buttons.SetDecide(false, true);
    buttons.SetText(SYS_2D_UI_BUTTON_QUIT, BsMenuMgr::s_MenuArg, "SYS_2D_UI");
    buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
    SetupTitle();
    m_DisabledMask = BsMenuMgr::s_DisabledPocketSlots;
    BsMenuMgr::s_DisabledPocketSlots = 0;
    m_SelectedMask = 0;
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;
    for (u32 i = 0; i < SLOT_NUM; i++) {
        m_Window.SetIconDisabled(i, (m_DisabledMask & (1 << i)) != 0);
    }
    BsMenuMgr::s_pInstance->m_HandGrabTimer = HAND_GRAB_TIMER;
    Start("BsMenuItemSelect", s_StateInfos, 9);
    s_IsOpen = true;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B0C8C (name after the RTTI)
oml::framework::Result BsMenuItemSelect::Calc()
{
    // the menu tab closes the menu
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuItemSelect::State_ButtonOut);
        FUN_006ab3f4(true);
        BsMenuMgr::s_Result = false;
    }
    m_NameWindow.Update();
    m_Title.Update();
    ButtonActionControl* buttons = &m_Button.m_Control;
    const bool isBusy = buttons->IsSelectOkDone() || buttons->IsSelectOkOngoing() || m_IsDecided;
    DragIconControl* control = &m_Window.m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Window.Update();
    const bool isDisabled =
        control->IsSelectOkDone() || control->IsSelectOkOngoing() || control->m_IsDragging || m_IsDecided;
    if (isDisabled) {
        buttons->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        buttons->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Button.Update();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B0E78 (name after the RTTI)
oml::framework::Result BsMenuItemSelect::Finalize()
{
    m_Window.Finalize();
    m_NameWindow.Finalize();
    m_Title.Finalize();
    m_Button.Finalize();
    BsMenuMgr::s_pMultiSelectCheck = NULL;
    s_IsOpen = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B0ED0 (name is ours)
void BsMenuItemSelect::SetupTitle()
{
    // (the menu kinds 8..45; the icon frames and labels of the titles)
    m_TitleKind = m_Kind;
    Control2Button& buttons = m_Button.m_Control;
    switch (m_Kind) {
    case 8:
        m_Title.Set(8, 19, SYS_2D_UI_TITLE_SAVE_WHERE);
        break;
    case 9:
        m_Title.Set(9, 30, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    case 10:
        m_Title.Set(10, 11, SYS_2D_UI_TITLE_SELL_WHAT);
        break;
    case 11:
        m_Title.Set(11, 21, SYS_2D_UI_TITLE_CHOOSE_SONG);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_AUDIO_DECIDE_ADD);
        break;
    case 12:
        m_Title.Set(12, 28, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 13:
        m_Title.Set(13, 31, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    case 14:
        m_Title.Set(14, 26, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 15:
        m_Title.Set(15, 27, SYS_2D_UI_TITLE_DONATE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 16:
        m_Title.Set(16, 27, SYS_2D_UI_TITLE_ASSESS_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 17:
        m_Title.Set(17, 30, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 18:
        m_Title.Set(18, 8, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 19:
        m_Title.Set(19, 12, SYS_2D_UI_TITLE_SHOW_WHAT);
        break;
    case 20:
        m_Title.Set(20, 11, SYS_2D_UI_TITLE_DISPLAY_WHAT);
        break;
    case 21:
        m_Title.Set(21, 30, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 22:
    case 23:
    case 24:
    case 25:
        m_Title.Set(m_Kind, 12, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    case 26:
    case 27:
        m_Title.Set(m_Kind, 14, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 28:
        m_Title.Set(28, 10, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 29:
        m_Title.Set(29, 10, SYS_2D_UI_TITLE_GIVE_WHAT_2);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 30:
        m_Title.Set(30, 22, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 31:
        m_Title.Set(31, 33, SYS_2D_UI_TITLE_SWAP_GYROID);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 32:
        m_Title.Set(32, 19, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 39:
    case 40:
        m_Title.Set(m_Kind, 30, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 38:
        m_Title.Set(38, 20, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 41:
        m_Title.Set(41, 37, SYS_2D_UI_TITLE_GIVE_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 42:
        m_Title.Set(42, 30, SYS_2D_UI_TITLE_THROW_AWAY_WHAT);
        break;
    case BsMenuMgr::MENU_ITEM_SELECT_WRAP:
        m_Title.Set(43, 35, SYS_2D_UI_TITLE_WRAP_WHAT);
        buttons.SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        break;
    case 44:
        m_Title.Set(44, 8, SYS_2D_UI_TITLE_SELL_WHAT);
        break;
    case 45:
        m_Title.Set(45, 18, SYS_2D_UI_TITLE_GIVE_WHAT);
        break;
    }
}

// 0x002B13FC (name after the RTTI)
BsMenuItemSelect::BsMenuItemSelect()
    : m_Selected(-1), m_NameIndex(-1), m_PendingNameIndex(-1), m_DisabledMask(0), m_SelectedMask(0),
      m_ErrorLabel(-1), m_IsMulti(BsMenuMgr::s_Unknown950D36), m_IsDecided(true), m_TitleKind(-1), m_WrapTimer(0)
{
}

// 0x002B15E8 (name after the RTTI)
// 0x002B15D8 (deleting dtor)
// 0x007776E4 (thunk)
// 0x007776D0 (deleting thunk)
DECOMP_NOINLINE DECOMP_NOIPA BsMenuItemSelect::~BsMenuItemSelect()
{
    // (only the members are destroyed)
}
