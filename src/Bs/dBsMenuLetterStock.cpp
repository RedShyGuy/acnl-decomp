#include "Bs/dBsMenuLetterStock.h"

#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvSave.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the stored letters (svholder::Mail): holders, pages and slots
const u32 HOLDER_NUM = 3;
const u32 PAGE_NUM = 6;
const u32 SLOT_NUM = 10;
// the first node index of the stock in the control (the letters of the player are 0..9)
const s32 STOCK_FIRST_INDEX = 10;
// the bit 7 of SvMail::letterType (the letter is shown disabled)
const u8 MAIL_FLAG_PRESENT_TAKEN = 0x80;
} // namespace

// 0x00950BD4
BsMenuLetterStock::ActionFunc BsMenuLetterStock::s_Actions[3] = {
    &BsMenuLetterStock::Action_Read,
    &BsMenuLetterStock::Action_Discard,
    &BsMenuLetterStock::Action_Cancel,
};

// 0x0084BD84
const BsMenuLetterStock::Info BsMenuLetterStock::s_StateInfos[7] = {
    {"入場", &BsMenuLetterStock::Trans_In, &BsMenuLetterStock::State_In},
    {"退場", &BsMenuLetterStock::Trans_Out, &BsMenuLetterStock::State_Out},
    {"監視処理", &BsMenuLetterStock::Trans_Main, &BsMenuLetterStock::State_Main},
    {"上部基底監視", &BsMenuLetterStock::Trans_UpperWatch, &BsMenuLetterStock::State_UpperWatch},
    {"手紙選択肢", &BsMenuLetterStock::Trans_LetterChoice, &BsMenuLetterStock::State_LetterChoice},
    {"子供終了待機", &BsMenuLetterStock::Trans_ChildWait, &BsMenuLetterStock::State_ChildWait},
    {"何もしない", &BsMenuLetterStock::Trans_None, &BsMenuLetterStock::State_None},
};

// (inline) the stock and the window rest
DECOMP_ALWAYS_INLINE bool BsMenuLetterStock::IsIdle()
{
    return m_Stock.::state::Mode<ChangeListBase>::GetState() == &ChangeListBase::State_Main &&
           m_Stock.::state::Mode<ChangeRentalBase>::GetState() == &ChangeRentalBase::State_Idle &&
           m_Window.GetState() == &LetterDragStockWindow::State_None;
}

// (inline) the icon of a node index
DECOMP_ALWAYS_INLINE void BsMenuLetterStock::UpdateIcon(s32 index)
{
    if (m_Stock.IsIconIndex(index)) {
        m_Stock.UpdateIcon(index);
    } else if (m_Window.IsLetterSlot(index)) {
        m_Window.UpdateLetterIcon(index);
    }
}

// 0x002C76AC 入場
void BsMenuLetterStock::State_In()
{
    if (IsIdle()) {
        m_IsBusy = false;
        Change(&BsMenuLetterStock::State_Main);
    }
}

// 0x002C778C 入場
void BsMenuLetterStock::Trans_In()
{
    m_Stock.StartIn();
    m_Window.StartIn();
}

// 0x002C77B8 (name is ours)
void BsMenuLetterStock::SwapLetters(s32 a, s32 b)
{
    SvMail* first = GetLetter(a);
    SvMail* second = GetLetter(b);
    SvMail mail;
    mail = *first;
    *first = *second;
    *second = mail;
    UpdateIcon(a);
    UpdateIcon(b);
    if (m_Stock.IsIconIndex(a) || m_Stock.IsIconIndex(b)) {
        m_IsChanged = true;
    }
}

// 0x002C7AA4 退場
void BsMenuLetterStock::State_Out()
{
    if (IsIdle()) {
        Stop();
        Change(&BsMenuLetterStock::State_None);
    }
}

// 0x002C7B80 退場
void BsMenuLetterStock::Trans_Out()
{
    m_Stock.StartOut();
    m_Window.StartOut();
    m_IsBusy = true;
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
}

// 0x002C7BDC 何もしない
void BsMenuLetterStock::State_None()
{
    // empty (in the original too)
}

// 0x002C7BE0 監視処理
void BsMenuLetterStock::State_Main()
{
    DragIconControl* control = &m_Control;
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex,
                                  &DragIconControl::GetNameIndexSimple)) {
        if (m_Stock.IsIconIndex(m_NameIndex) || m_Window.IsLetterSlot(m_NameIndex)) {
            GetLetter(m_NameIndex)->GetSenderName(&m_NameWord);
            nw::lyt::Pane* pane;
            if (m_Stock.IsIconIndex(m_NameIndex)) {
                pane = m_Stock.GetParentPane(m_NameIndex);
            } else if (m_Window.IsLetterSlot(m_NameIndex)) {
                pane = m_Window.GetIconParentPane(m_NameIndex);
            } else {
                pane = NULL;
            }
            m_NameWindow.Open(&m_NameWord, pane, &VEC3_ZERO);
        } else {
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
        }
    }
    if (control->IsSelectOkDone()) {
        if (control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
            // a letter was dropped onto another one
            SwapLetters(control->GetCurrentIndex(), control->GetDropTargetIndex());
            control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
        } else {
            if (m_Stock.ChangePage(control->GetPressedIndex())) {
                Change(&BsMenuLetterStock::State_UpperWatch);
                return;
            }
            control->UnselectCurrent();
            control->Reset();
            return;
        }
    } else if (control->IsSelectingOk()) {
        if (!((control->IsSelectOkDone() || control->IsSelectOkOngoing()) && control->m_pDropTarget != NULL)) {
            const s32 selected = control->GetSelectedIndex();
            if (m_Stock.ChangeHolder(selected)) {
                Change(&BsMenuLetterStock::State_UpperWatch);
                return;
            }
            if (!m_Stock.IsIconIndex(selected) && !m_Window.IsLetterSlot(selected)) {
                return;
            }
            if (m_Stock.IsIconIndex(selected)) {
                m_IsChanged = true;
            }
            m_SelectedIndex = selected;
            Change(&BsMenuLetterStock::State_LetterChoice);
            return;
        }
    }
    if (m_Stock.m_Button.IsSelectOkDone()) {
        Change(&BsMenuLetterStock::State_Out);
    }
}

// 0x002C7ED8 何もしない
void BsMenuLetterStock::Trans_None()
{
    // empty (in the original too)
}

// 0x002C7EDC 監視処理
void BsMenuLetterStock::Trans_Main()
{
    if (m_NameWindow.IsWaiting()) {
        m_PendingNameIndex = -1;
        m_NameIndex = -1;
        if (m_NameWindow.m_IsShown == true) {
            m_NameWindow.Hide();
        }
    }
}

// 0x002C7F34 (name is ours)
void BsMenuLetterStock::Action_Cancel()
{
    m_Control.Reset();
    Change(&BsMenuLetterStock::State_Main);
}

// 0x002C7F60 (name is ours)
bool BsMenuLetterStock::CanDrop(s32, s32)
{
    return false;
}

// 0x002C7F68 手紙選択肢
void BsMenuLetterStock::State_LetterChoice()
{
    script::ChoiceStandardItem* choice = &m_Choice;
    if (choice->CallIsIdle()) {
        (this->*s_Actions[choice->CallGetChosenItem()->m_Data])();
        return;
    }
    if (choice->CallIsWindowClosed() && choice->CallGetCursor() == 0) {
        choice->m_Window.m_IsCursorRestored = false;
    }
}

// 0x002C8000 上部基底監視
void BsMenuLetterStock::State_UpperWatch()
{
    if (m_Stock.::state::Mode<ChangeListBase>::GetState() == &ChangeListBase::State_Main &&
        m_Control.IsSelectOkDone()) {
        m_Control.Reset();
        Change(&BsMenuLetterStock::State_Main);
    }
}

// 0x002C8080 手紙選択肢
void BsMenuLetterStock::Trans_LetterChoice()
{
    m_Control.UpdateItemWindow(&m_Choice);
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    LetterDragWindowBase::SetupLetterChoices(&m_Choice, GetLetter(m_SelectedIndex));
}

// 0x002C80E0 上部基底監視
void BsMenuLetterStock::Trans_UpperWatch()
{
    // empty (in the original too)
}

// 0x002C80E4 (name is ours)
void BsMenuLetterStock::Action_Read()
{
    SvMail* mail = GetLetter(m_SelectedIndex);
    if (mail->GetStatus() == SvMail::STATUS_UNREAD) {
        mail->MarkOpened();
        UpdateIcon(m_SelectedIndex);
    }
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    BsMenuMgr::OpenLetterMgr(mail, 1, BsMenuMgr::MENU_LETTER);
    Change(&BsMenuLetterStock::State_ChildWait);
}

// 0x002C81A8 子供終了待機
void BsMenuLetterStock::State_ChildWait()
{
    if (m_IsChildOpen) {
        if (BsMenuLetterMgr::s_pInstance == NULL) {
            m_Control.Reset();
            Change(&BsMenuLetterStock::State_Main);
        }
    } else if (BsMenuLetterMgr::s_pInstance != NULL) {
        m_IsChildOpen = true;
    }
}

// 0x002C8218 子供終了待機
void BsMenuLetterStock::Trans_ChildWait()
{
    m_IsChildOpen = false;
}

// 0x002C822C (name is ours)
void BsMenuLetterStock::Action_Discard()
{
    GetLetter(m_SelectedIndex)->Clear();
    UpdateIcon(m_SelectedIndex);
    DragIconControl* control = &m_Control;
    SoundMgr::PlaySound(SE_SYS_ERASE, control->GetCurrentPan());
    control->Reset();
    Change(&BsMenuLetterStock::State_Main);
}

// 0x002C82DC slot 0x30
oml::framework::Result BsMenuLetterStock::Draw()
{
    m_NameWindow.Draw();
    m_Choice.Draw();
    LetterDragStockWindow* window = &m_Window;
    window->LetterDragWindowBase::Draw();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&window->m_Layout, true);
    m_Stock.ChangeListBase::Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C8338 slot 0x0C
oml::framework::Result BsMenuLetterStock::Initialize()
{
    if (m_InitStep == 0) {
        m_InitStep = 1;
    }
    bool isRead = m_Reader.ReadArc("Layout/Letter/ltr_win.arc");
    isRead &= m_Stock.ReadArchive();
    isRead &= m_Window.LetterDragWindowBase::ReadArchive();
    if (!(m_NameWindow.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 1: {
        svholder::Mail* storage = SvGetMail();
        if (storage->Func76FE30()) {
            // the stored letters get the data of the current player
            SvPlayer* player = g_PlayerWork.own.pPlayer;
            for (u32 holder = 0; holder < HOLDER_NUM; holder++) {
                for (u32 page = 0; page < PAGE_NUM; page++) {
                    for (u32 slot = 0; slot < SLOT_NUM; slot++) {
                        const PlayerSaveNumber saveNo = SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(4));
                        Func6BC774(storage->GetLetter(holder, page, slot),
                                   reinterpret_cast<uptr>(&player->badges.unk_0xE0),
                                   &player->playerInfo, saveNo);
                    }
                }
            }
            storage->Func6CD77C();
        }
        if (!m_Stock.Setup(STOCK_FIRST_INDEX, &m_Window.m_Reader)) {
            return oml::framework::RESULT_RETRY;
        }
        m_InitStep++;
    }
    // fall through
    case 2:
        if (!m_Window.Setup(&m_Reader)) {
            return oml::framework::RESULT_RETRY;
        }
        // the letters with bit 7 of letterType are disabled
        for (u32 i = 0; i < LetterDragWindowBase::LETTER_NUM; i++) {
            if (m_Window.m_Nodes[m_Window.GetLetterIndex(i)].m_pMail->letterType & MAIL_FLAG_PRESENT_TAKEN) {
                m_Window.GetNode(i)->SetDisabled(true);
            }
        }
        m_InitStep++;
        return oml::framework::RESULT_RETRY;
    case 3:
        m_NameWindow.Setup(NULL);
        m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        m_Control.InitializeDrag();
        m_Control.m_pCanDrop = &BsMenuLetterStock::CanDrop;
        m_Control.AddGroup(&m_Window.m_Group);
        m_Control.AddGroup(&m_Stock.m_HolderGroup);
        m_Control.AddGroup(&m_Stock.m_PageGroup);
        m_Control.AddGroup(&m_Stock.m_IconGroup);
        m_Control.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
        Start("BsMenuLetterStock", s_StateInfos, 7);
        m_InitStep++;
        break;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C8680 slot 0x24
oml::framework::Result BsMenuLetterStock::Calc()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuLetterStock::State_Out);
        FUN_006ab3f4(true);
        m_IsChanged = false;
    }
    ButtonActionControl* button = &m_Stock.m_Button;
    const bool isBusy = m_IsBusy || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    control->DragIconControl::Update();
    m_Window.LetterDragStockWindow::Update();
    const bool isDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                            control->m_IsDragging;
    if (isDisabled) {
        button->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        button->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Stock.ChangeListBase::Update();
    Call();
    m_NameWindow.Update();
    m_Choice.Run();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C8904 slot 0x18
oml::framework::Result BsMenuLetterStock::Finalize()
{
    m_Control.Finalize();
    m_Stock.ChangeListBase::Finalize();
    m_Window.LetterDragWindowBase::Finalize();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_Reader.Clear();
    BsMenuMgr::s_Result = m_IsChanged != false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C8974 (name is ours)
SvMail* BsMenuLetterStock::GetLetter(s32 index)
{
    if (m_Stock.IsIconIndex(index)) {
        return m_Stock.GetLetter(index);
    }
    if (!m_Window.IsLetterSlot(index) || !m_Window.IsLetterSlot(index)) {
        return NULL;
    }
    return m_Window.m_Nodes[m_Window.GetLetterIndex(index)].m_pMail;
}

// 0x002C89F4 (name after the RTTI)
BsMenuLetterStock::BsMenuLetterStock()
    : m_NameIndex(-1), m_PendingNameIndex(-1), m_SelectedIndex(-1), m_IsChanged(false), m_IsBusy(true), m_InitStep(0),
      m_IsChildOpen(false)
{
}

// 0x002C8B88 slot 0x00
// 0x002C8B78 (deleting dtor)
// 0x00777774 (thunk)
// 0x00777760 (deleting thunk)
BsMenuLetterStock::~BsMenuLetterStock()
{
    // (only the members are destroyed)
}

// 0x007F09A8
template oml::framework::Process* oml::framework::Process::Create<BsMenuLetterStock>();
