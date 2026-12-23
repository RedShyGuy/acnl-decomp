#include "Bs/dBsMenuItemChange.h"
#include "Player/dPlayerApi.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsSvMgr.h"
#include "fgobj/dPlace.h"
#include "script/dMgr.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dSysErrorLabel.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"

#include <string.h>

namespace {
// the layer of the hand cursor (BsMenuMgr::m_HandGrabTimer)
const u8 HAND_GRAB_TIMER = 12;
// the sound of the talk window of the warnings
const u8 TALK_OPEN_SOUND = 2;
// the player PlayerIsSwimming tests
const u32 PLAYER_SELF = 4;
} // namespace

// 0x0084B8DC
const BsMenuItemChange::Info BsMenuItemChange::s_StateInfos[10] = {
    {"In", &BsMenuItemChange::Trans_In, &BsMenuItemChange::State_In},
    {"Out", &BsMenuItemChange::Trans_Out, &BsMenuItemChange::State_Out},
    {"Btn In", &BsMenuItemChange::Trans_ButtonIn, &BsMenuItemChange::State_ButtonIn},
    {"Btn Out", &BsMenuItemChange::Trans_ButtonOut, &BsMenuItemChange::State_ButtonOut},
    {"Wait", &BsMenuItemChange::Trans_Wait, &BsMenuItemChange::State_Wait},
    {"select Wait", &BsMenuItemChange::Trans_SelectWait, &BsMenuItemChange::State_SelectWait},
    {"throw wait", &BsMenuItemChange::Trans_ThrowWait, &BsMenuItemChange::State_ThrowWait},
    {"plant wait", &BsMenuItemChange::Trans_PlantWait, &BsMenuItemChange::State_PlantWait},
    {"warning", &BsMenuItemChange::Trans_Warning, &BsMenuItemChange::State_Warning},
    {"idle", &BsMenuItemChange::Trans_Idle, &BsMenuItemChange::State_Idle},
};

// 0x00950B7C
BsMenuItemChange::ActionFunc BsMenuItemChange::s_Actions[ACTION_NUM] = {
    &BsMenuItemChange::Action_Swap,    &BsMenuItemChange::Action_Plant,   &BsMenuItemChange::Action_Bury,
    &BsMenuItemChange::Action_Release, &BsMenuItemChange::Action_Discard, &BsMenuItemChange::Action_Quit,
};

// 0x007F01E0
template oml::framework::Process* oml::framework::Process::Create<BsMenuItemChange>();

// 0x002AE840 (name is ours)
void BsMenuItemChange::PutNewItem()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    BsMenuMgr::s_Result = true;
    SvFgName item(BsMenuMgr::s_Item);
    Func2BFF98(inventory, m_Slot, &item, 0, 1);
    Func26D8E4(&m_ItemWindow);
}

// 0x002AE8A8 (name from the table)
void BsMenuItemChange::State_Idle()
{
    // empty (in the original too)
}

// 0x002AE8AC (name from the table)
void BsMenuItemChange::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002AE8B0 (name from the table)
void BsMenuItemChange::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuItemChange::State_Wait);
    }
}

// 0x002AE8E4 (name from the table)
void BsMenuItemChange::Trans_ButtonIn()
{
    m_Button.m_Control.StartIn();
}

// 0x002AE8F0 (name from the table)
void BsMenuItemChange::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuItemChange::State_Out);
    }
}

// 0x002AE924 (name from the table)
void BsMenuItemChange::Trans_ButtonOut()
{
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    if (m_NameWindow.m_IsShown) {
        m_NameWindow.Hide();
    }
    m_Button.m_Control.StartOut();
}

// 0x002AE964 (name is ours)
bool BsMenuItemChange::BuildChoices(u32 slot)
{
    const SvFgName* item = m_ItemWindow.GetItem(slot);
    const SvPlayerInventory::ItemAppearance appearance = m_ItemWindow.GetAppearance(slot);
    {
        script::WordFix<40> title;
        m_ItemWindow.GetItemName(&title, slot);
        m_Choice.SetTitle(title);
    }
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    const u16 id = item->GetFgNameId();
    if (m_ItemWindow.Func26FEA0(item, appearance)) {
        choices[num].SetLabel(file, SYS_2D_UI_SWAP, 0, 0, ACTION_SWAP, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.m_Window.m_KeepCursorMask |= 1;
        num = 1;
    }
    if (m_ItemWindow.Func26FE64(item)) {
        choices[num].SetLabel(file, SYS_2D_UI_PLANT, 0, 0, ACTION_PLANT, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.m_Window.m_KeepCursorMask |= 1 << num;
        num++;
    }
    if (m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_THROW_SWAP && !item->IsEmpty() && stage::IsKind(stage::KIND_OUTDOOR,
                                                                                              stage::GetCurrent()) &&
        (Func76D49C(item) || item->Func769190())) {
        choices[num].SetLabel(file, SYS_2D_UI_BURY, 0, 0, ACTION_BURY, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.m_Window.m_KeepCursorMask |= 1 << num;
        num++;
    }
    if (m_ItemWindow.IsInsectOutdoors(item)) {
        choices[num].SetLabel(file, id == SvFgName::NAME_CICADA_SHELL ? SYS_2D_UI_TOSS : SYS_2D_UI_RELEASE, 0, 0,
                              ACTION_RELEASE,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.m_Window.m_KeepCursorMask |= 1 << num;
        num++;
    }
    if (m_ItemWindow.IsFishOutdoors(item) && m_CanRelease) {
        choices[num].SetLabel(file, (id == SvFgName::NAME_SEAWEED ||
                                     id == SvFgName::NAME_SEA_GRAPES) ? SYS_2D_UI_TOSS : SYS_2D_UI_RELEASE, 0, 0,
                              ACTION_RELEASE, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.m_Window.m_KeepCursorMask |= 1 << num;
        num++;
    }
    if (!item->IsEmpty() && stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
        item->GetKind() == item::KIND_SNOW_CRYSTAL) {
        choices[num].SetLabel(file, SYS_2D_UI_TOSS, 0, 0, ACTION_RELEASE, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.m_Window.m_KeepCursorMask |= 1 << num;
        num++;
    }
    choices[num].SetLabel(file, SYS_2D_UI_CANCEL, 0, 0, ACTION_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    m_Choice.Start(count, num);
    for (s32 i = 0; i < count; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x002AEE18 (name is ours)
void BsMenuItemChange::Action_Bury()
{
    fgobj::FinishPendingRequest(m_ItemWindow.GetItem(m_Slot));
    PutNewItem();
    Change(&BsMenuItemChange::State_Out);
}

// 0x002AEE50 (name from the table)
void BsMenuItemChange::State_In()
{
    if (!m_ItemWindow.IsMoving()) {
        Change(&BsMenuItemChange::State_ButtonIn);
    }
}

// 0x002AEE80 (name from the table)
void BsMenuItemChange::Trans_In()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_ITEM);
    m_ItemWindow.RequestItemWinIn();
}

// 0x002AEEA8 (name is ours)
void BsMenuItemChange::Action_Plant()
{
    m_PlantHandle = fgobj::RequestPlant(m_ItemWindow.GetItem(m_Slot));
    if (m_PlantHandle == -1) {
        m_Message = SYS_ERROR_CANNOT_PLANT;
        Change(&BsMenuItemChange::State_Warning);
        return;
    }
    if (m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_PENDING || m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_THROW_SWAP) {
        fgobj::CancelPendingRequest();
    }
    Change(&BsMenuItemChange::State_PlantWait);
}

// 0x002AEF14 (name is ours)
void BsMenuItemChange::Action_Swap()
{
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent()) && item->Func30B658()) {
        BsMenuMgr::s_Result = false;
        Change(&BsMenuItemChange::State_Out);
        return;
    }
    item = m_ItemWindow.GetItem(m_Slot);
    switch (m_Kind) {
    case BsMenuMgr::MENU_ITEM_CHANGE_PENDING:
        m_PlaceHandle = fgobj::FinishPendingRequest(item);
        break;
    case BsMenuMgr::MENU_ITEM_CHANGE_THROW_SWAP:
        m_PlaceHandle = fgobj::RequestThrowSwap(item);
        if (m_PlaceHandle == -1) {
            m_Message = SYS_ERROR_NO_ROOM;
            Change(&BsMenuItemChange::State_Warning);
            return;
        }
        PutNewItem();
        Change(&BsMenuItemChange::State_ThrowWait);
        return;
    case BsMenuMgr::MENU_ITEM_CHANGE_THROW:
    case BsMenuMgr::MENU_ITEM_CHANGE_THROW_2:
        m_PlaceHandle = fgobj::RequestThrow(item);
        if (m_PlaceHandle == -1) {
            m_Message = SYS_ERROR_NO_ROOM;
            Change(&BsMenuItemChange::State_Warning);
            return;
        }
        PutNewItem();
        Change(&BsMenuItemChange::State_ThrowWait);
        return;
    }
    if (m_PlaceHandle == -1) {
        return;
    }
    PutNewItem();
    Change(&BsMenuItemChange::State_Out);
}

// 0x002AF048 (name from the table)
void BsMenuItemChange::State_PlantWait()
{
    SvGetCurrentPlayer();
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_PlantHandle);
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        PutNewItem();
        BsMenuMgr::CountPlanted(m_ItemWindow.GetItem(m_Slot));
        Change(&BsMenuItemChange::State_Out);
    } else if (state == fgobj::PlaceRequest::STATE_FAIL) {
        m_Message = SYS_ERROR_CANNOT_PLANT;
        Change(&BsMenuItemChange::State_Warning);
    }
}

// 0x002AF0C4 (name from the table)
void BsMenuItemChange::State_Out()
{
    if (!m_ItemWindow.IsMoving()) {
        Change(&BsMenuItemChange::State_Idle);
        StopSelf();
    }
}

// 0x002AF100 (name from the table)
void BsMenuItemChange::State_ThrowWait()
{
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_PlaceHandle);
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        Change(&BsMenuItemChange::State_Out);
    } else if (state == fgobj::PlaceRequest::STATE_FAIL) {
        m_Message = SYS_ERROR_NO_SPACE;
        Change(&BsMenuItemChange::State_Warning);
    }
}

// 0x002AF158 (name from the table)
void BsMenuItemChange::Trans_PlantWait()
{
    // empty (in the original too)
}

// 0x002AF15C (name from the table)
void BsMenuItemChange::Trans_Out()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    m_ItemWindow.RequestItemWinOut();
}

// 0x002AF184 (name from the table)
void BsMenuItemChange::Trans_ThrowWait()
{
    // empty (in the original too)
}

// 0x002AF188 (name is ours)
void BsMenuItemChange::Action_Quit()
{
    Change(&BsMenuItemChange::State_Wait);
}

// 0x002AF1A4 (name from the table)
void BsMenuItemChange::State_Wait()
{
    DragIconControl* control = &m_ItemWindow.m_Control;
    if (control->CanShowName()) {
        const s32 index = control->GetSelectedIndex();
        if (m_NameIndex != index && m_NameWindow.IsWaiting()) {
            if (m_NameWindow.m_IsShown) {
                if (index != -1) {
                    m_NameWindow.Hide();
                } else {
                    m_NameWindow.Close();
                }
            } else {
                m_NameIndex = index;
                if (index != -1) {
                    script::WordFix<40> name;
                    m_ItemWindow.GetItemName(&name, m_NameIndex);
                    m_NameWindow.Open(&name, control->GetCurrentParentPane(), &VEC3_ZERO);
                }
            }
        }
    } else {
        if (m_NameWindow.m_IsShown) {
            m_NameWindow.Close();
        }
        m_NameIndex = -1;
    }
    if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
        // the choices of the item of the slot
        if (m_Slot != -1) {
            m_ItemWindow.SetIconSelected(m_Slot, false);
        }
        m_Slot = control->GetSelectedIndex();
        m_Choice.m_Window.SetNameVisible(BsMenuMgr::Get()->m_HandMode == 0);
        m_IsDecided = true;
        const s32 slot = m_Slot;
        m_Choice.m_Window.m_pAttachPane = control->GetCurrentParentPane();
        nn::math::VEC3 position;
        control->GetCurrentPosition(&position);
        m_Choice.m_Window.m_AttachPosition = position;
        BuildChoices(slot);
        Change(&BsMenuItemChange::State_SelectWait);
        return;
    }
    if (m_Button.m_Control.IsSelectOkDone()) {
        m_IsDecided = true;
        BsMenuMgr::s_Result = false;
        Change(&BsMenuItemChange::State_ButtonOut);
    }
}

// 0x002AF454 (name from the table)
void BsMenuItemChange::Trans_Wait()
{
    m_Slot = -1;
    m_NameIndex = -1;
    m_IsDecided = false;
    m_ItemWindow.EndDrag();
    if (m_ItemWindow.m_IsMulti) {
        m_ItemWindow.m_MultiIconGroup.HideMarker();
    } else {
        m_ItemWindow.m_IconGroup.HideMarker();
    }
}

// 0x002AF4B4 (name is ours)
void BsMenuItemChange::Action_Release()
{
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    bool isReleased;
    switch (item->GetKind()) {
    case item::KIND_FISH:
    case item::KIND_DIVE_FISH:
        isReleased = PlayerStartThrowInsectfish(item, &m_ReleasePosition, false);
        break;
    case item::KIND_INSECT:
    case item::KIND_SNOW_CRYSTAL:
        isReleased = PlayerStartReleaseInsect(item, false);
        break;
    default:
        isReleased = false;
        break;
    }
    if (!isReleased) {
        m_Message = SYS_ERROR_NO_ROOM;
        Change(&BsMenuItemChange::State_Warning);
        return;
    }
    if (m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_PENDING || m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_THROW_SWAP) {
        fgobj::CancelPendingRequest();
    }
    PutNewItem();
    Change(&BsMenuItemChange::State_Out);
}

// 0x002AF570 (name from the table)
void BsMenuItemChange::State_Warning()
{
    if (m_pOwner->IsFinished()) {
        script::Mgr::s_pInstance->m_pTalk->ReleaseRecept();
        Change(&BsMenuItemChange::State_Wait);
    }
}

// 0x002AF5B8 (name from the table)
void BsMenuItemChange::Trans_Warning()
{
    SetFile(BsSvMgr::s_ErrorFile);
    SetNumberText(m_Message);
    script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
    talk->SetRecept(this);
    talk->SetOpenSound(TALK_OPEN_SOUND);
    m_pOwner->Next(true);
}

// 0x002AF61C (name is ours)
void BsMenuItemChange::Action_Discard()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    if (m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_PENDING || m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_THROW_SWAP) {
        fgobj::CancelPendingRequest();
    }
    BsMenuMgr::s_Result = true;
    Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
    m_ItemWindow.UpdateIcon(m_Slot);
    SoundMgr::PlaySound(SE_SYS_ERASE, m_ItemWindow.m_Control.GetCurrentPan());
    SvFgName item(BsMenuMgr::s_Item);
    Func2BFF98(inventory, m_Slot, &item, 0, 1);
    Change(&BsMenuItemChange::State_Out);
}

// 0x002AF6E0 (name from the table)
void BsMenuItemChange::State_SelectWait()
{
    script::ChoiceStandardItem* choice = &m_Choice;
    if (!choice->CallIsIdle()) {
        return;
    }
    const script::ChoiceItem* chosen = choice->CallGetChosenItem();
    choice->CallGetCursor();
    (this->*s_Actions[chosen->m_Data])();
}

// 0x002AF754 (name from the table)
void BsMenuItemChange::Trans_SelectWait()
{
    // empty (in the original too)
}

// 0x002AF758 (name after the RTTI)
oml::framework::Result BsMenuItemChange::Draw()
{
    m_ItemWindow.Draw();
    m_Choice.Draw();
    m_NameWindow.Draw();
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AF794 (name after the RTTI)
oml::framework::Result BsMenuItemChange::Initialize()
{
    u32 kind = ItemDragWindow::KIND_CHANGE;
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) || stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        kind = ItemDragWindow::KIND_CHANGE_ISLAND;
    }
    bool isRead = m_NameWindow.ReadArchive();
    if (!(isRead &= m_ItemWindow.ReadArchives(kind))) {
        return oml::framework::RESULT_RETRY;
    }
    if (!(m_Button.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    m_WindowKind = kind;
    if (!m_ItemWindow.Setup(kind, false)) {
        return oml::framework::RESULT_RETRY;
    }
    m_ItemWindow.m_Control.m_IsDragEnabled = false;
    if (m_WindowKind != ItemDragWindow::KIND_CHANGE_ISLAND) {
        m_LetterLayout.Setup(&m_ItemWindow.m_Reader);
        m_LetterLayout.Attach(m_ItemWindow.m_Layout.FindPane("N_pos_ltr"));
    }
    m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
    m_NameWindow.Setup(NULL);
    m_Button.Setup(1);
    Control1Button& button = m_Button.m_Control;
    button.SetDecide(true);
    button.SetText(SYS_2D_UI_BUTTON_QUIT, "SYS_2D_UI");
    button.SetInput(BsMenuMgr::INPUT_B);
    button.SetSeOk(SE_SYS_CANCEL);
    button.m_Flags2 &= ~ButtonActionControl::CAN_RELEASE;
    m_DisabledMask = 0;
    m_CanRelease = false;
    if (m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_THROW_2) {
        memcpy(&m_ReleasePosition, BsMenuMgr::s_ReleasePosition, sizeof(m_ReleasePosition));
        m_CanRelease = true;
    } else if (PlayerFindReleaseWater(&m_ReleasePosition)) {
        m_CanRelease = true;
    }
    SetupDisabledSlots();
    BsMenuMgr::s_pInstance->m_HandGrabTimer = HAND_GRAB_TIMER;
    m_Unknown0xEE = 0;
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;
    Start("BsMenuItemChange", s_StateInfos, 10);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AFA78 (name after the RTTI)
oml::framework::Result BsMenuItemChange::Calc()
{
    // the menu tab closes the menu
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuItemChange::State_ButtonOut);
        BsMenuMgr::s_Result = false;
        FUN_006ab3f4(true);
    }
    m_Choice.Run();
    m_NameWindow.Update();
    ButtonActionControl* button = &m_Button.m_Control;
    const bool isBusy = m_IsDecided || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_ItemWindow.m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_ItemWindow.Update();
    const bool isDisabled =
        control->IsSelectOkDone() || control->IsSelectOkOngoing() || control->m_IsDragging || m_IsDecided;
    if (isDisabled) {
        button->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        button->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Button.Update();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AFC70 (name after the RTTI)
oml::framework::Result BsMenuItemChange::Finalize()
{
    if (m_WindowKind != ItemDragWindow::KIND_CHANGE_ISLAND) {
        m_LetterLayout.Detach();
    }
    m_ItemWindow.Finalize();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_Button.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AFCC4 (name is ours)
void BsMenuItemChange::SetupDisabledSlots()
{
    for (u32 slot = 0; slot < SLOT_NUM; slot++) {
        const SvFgName* item = m_ItemWindow.GetItem(slot);
        bool isDisabled = true;
        if (m_ItemWindow.GetAppearance(slot) == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT) {
            // only items that can be given up somehow
            if (item->IsEmpty()) {
                isDisabled = false;
            } else if (m_ItemWindow.Func26FE64(item)) {
                isDisabled = PlayerIsSwimming(PLAYER_SELF);
            } else if (m_ItemWindow.Func76B74C(slot)) {
                isDisabled = PlayerIsSwimming(PLAYER_SELF);
            } else if (m_ItemWindow.IsFishOutdoors(item) && m_CanRelease) {
                isDisabled = false;
            } else if (m_ItemWindow.IsInsectOutdoors(item)) {
                isDisabled = PlayerIsSwimming(PLAYER_SELF);
            } else if (!item->IsEmpty() && stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
                       item->GetKind() == item::KIND_SNOW_CRYSTAL) {
                isDisabled = PlayerIsSwimming(PLAYER_SELF);
            }
            if (m_Kind == BsMenuMgr::MENU_ITEM_CHANGE_THROW_SWAP && !item->IsEmpty() &&
                stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && (Func76D49C(item) || item->Func769190())) {
                const item::Kind kind = item->GetKind();
                isDisabled = kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT;
            }
        }
        if (isDisabled) {
            m_DisabledMask |= 1 << slot;
        } else {
            m_DisabledMask &= ~(1 << slot);
        }
        m_ItemWindow.SetIconDisabled(slot, isDisabled);
    }
}

// 0x002AFEF4 (name after the RTTI)
BsMenuItemChange::BsMenuItemChange()
    : m_Slot(-1), m_NameIndex(-1), m_PlaceHandle(-1), m_Message(-1), m_PlantHandle(-1), m_CanRelease(false),
      m_DisabledMask(0), m_Unknown0xEE(0), m_Unknown0xF0(-1), m_IsDecided(true), m_WindowKind(10)
{
}

// 0x002B003C (name after the RTTI)
// 0x007776AC (deleting thunk 40)
// 0x007776C0 (thunk 40)
// 0x002B002C (deleting dtor)
// 0x00774C88 (thunk 164)
// 0x00774C74 (deleting thunk 164)
BsMenuItemChange::~BsMenuItemChange()
{
    // (only the members are destroyed)
}
