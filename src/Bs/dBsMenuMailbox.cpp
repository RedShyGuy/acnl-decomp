#include "Bs/dBsMenuMailbox.h"

#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsSvMgr.h"
#include "script/dMgr.h"
#include "script/dSysErrorLabel.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvMail.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the first slot of the mailbox in the control (the letters of the player are 0..9)
const u32 POST_FIRST_SLOT = 10;
// the frames until a letter that flies from the mailbox is set
const s32 MOVE_WAIT_FIRST = 6;
const s32 MOVE_WAIT_NEXT = 2;
// the opening sound of the talk of the error message (TalkSystem::SetOpenSound)
const u8 ERROR_OPEN_SOUND = 2;
// the argument of BsMenuMgr::OpenLetterMgr
const u32 LETTER_MGR_ARG = 1;
} // namespace

// 0x00950C0C
BsMenuMailbox* BsMenuMailbox::s_pInstance;

// 0x00950C14
BsMenuMailbox::ActionFunc BsMenuMailbox::s_Actions[3] = {
    &BsMenuMailbox::Action_Read,
    &BsMenuMailbox::Action_Discard,
    &BsMenuMailbox::Action_Cancel,
};

// 0x0084BF64
const ::state::Mode<BsMenuMailbox>::Info BsMenuMailbox::s_StateInfos[9] = {
    {"入場", &BsMenuMailbox::Trans_In, &BsMenuMailbox::State_In},
    {"退場", &BsMenuMailbox::Trans_Out, &BsMenuMailbox::State_Out},
    {"手紙移動処理", &BsMenuMailbox::Trans_LetterMove, &BsMenuMailbox::State_LetterMove},
    {"監視処理", &BsMenuMailbox::Trans_Main, &BsMenuMailbox::State_Main},
    {"選択肢クローズ待ち", &BsMenuMailbox::Trans_ChoiceCloseWait, &BsMenuMailbox::State_ChoiceCloseWait},
    {"子供メニュー登録待ち", &BsMenuMailbox::Trans_ChildRegisterWait, &BsMenuMailbox::State_ChildRegisterWait},
    {"手紙終了待ち", &BsMenuMailbox::Trans_LetterEndWait, &BsMenuMailbox::State_LetterEndWait},
    {"エラーメッセージ表示", &BsMenuMailbox::Trans_ErrorMessage, &BsMenuMailbox::State_ErrorMessage},
    {"何もしない", &BsMenuMailbox::Trans_None, &BsMenuMailbox::State_None},
};

// (inline) the icon of a slot is updated
DECOMP_ALWAYS_INLINE void BsMenuMailbox::UpdateIcon(s32 slot)
{
    if (m_Post.IsLetterSlot(slot)) {
        m_Post.UpdateIcon(slot);
    } else if (m_LetterWindow.IsLetterSlot(slot)) {
        m_LetterWindow.UpdateLetterIcon(slot);
    }
}

// 0x0021ED24 入場
void BsMenuMailbox::State_In()
{
    if (m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait &&
        !m_Post.m_IsBusy) {
        bool isFull;
        if (MoveLetter(&isFull)) {
            m_MoveWait = MOVE_WAIT_FIRST;
            Change(&BsMenuMailbox::State_LetterMove);
        } else if (isFull) {
            Change(&BsMenuMailbox::State_ErrorMessage);
        } else {
            Change(&BsMenuMailbox::State_Main);
        }
    }
}

// 0x0021EDF8 slot 0x44
void BsMenuMailbox::OnClose()
{
    m_IsClosed = true;
}

// 0x0021EE08 退場
void BsMenuMailbox::State_Out()
{
    if (m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait &&
        !m_Post.m_IsBusy) {
        Stop();
        Change(&BsMenuMailbox::State_None);
    }
}

// 0x0021EE88 退場
void BsMenuMailbox::Trans_Out()
{
    ButtonActionControl::DisableHandCursor();
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    m_LetterWindow.RequestOut();
    m_Post.StartOut();
}

// 0x0021EEC8 何もしない
void BsMenuMailbox::State_None()
{
    // empty (in the original too)
}

// 0x0021EECC 監視処理
void BsMenuMailbox::State_Main()
{
    DragIconControl* control = &m_Control;
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex,
                                  &DragIconControl::GetNameIndexSimple)) {
        SvMail* mail = GetMail(m_NameIndex);
        if (mail != NULL) {
            script::WordFix<40> name;
            mail->GetSenderName(&name);
            const s32 index = m_NameIndex;
            nw::lyt::Pane* pane;
            if (m_Post.IsLetterSlot(index)) {
                pane = m_Post.GetParentPane(index);
            } else if (m_LetterWindow.IsLetterSlot(index)) {
                pane = m_LetterWindow.GetIconParentPane(index);
            } else {
                pane = NULL;
            }
            m_NameWindow.Open(&name, pane, &VEC3_ZERO);
        } else {
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
        }
    }
    if (control->IsSelectOkDone()) {
        if (control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
            // a letter was dropped onto another one: swapped
            const s32 src = control->GetCurrentIndex();
            const s32 dst = control->GetDropTargetIndex();
            SvMail mail;
            mail = *GetMail(dst);
            *GetMail(dst) = *GetMail(src);
            *GetMail(src) = mail;
            UpdateIcon(src);
            UpdateIcon(dst);
            control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
        }
    } else if (control->IsSelectingOk()) {
        m_SelectedIndex = control->GetSelectedIndex();
        script::ChoiceStandardItem* choice = &m_Choice;
        choice->m_Window.SetNameVisible(!BsMenuMgr::Get()->m_HandMode);
        choice->m_Window.m_pAttachPane = control->GetCurrentParentPane();
        nn::math::VEC3 position;
        control->GetCurrentPosition(&position);
        choice->m_Window.m_AttachPosition = position;
        LetterDragWindowBase::SetupLetterChoices(choice, GetMail(m_SelectedIndex));
        m_IsBusy = true;
        if (m_NameWindow.m_IsShown) {
            m_NameWindow.Hide();
        }
        Change(&BsMenuMailbox::State_ChoiceCloseWait);
        return;
    }
    if (m_Post.m_Button.IsSelectOkDone()) {
        m_IsBusy = true;
        Change(&BsMenuMailbox::State_Out);
    }
}

// 0x0021F470 何もしない
void BsMenuMailbox::Trans_None()
{
    // empty (in the original too)
}

// 0x0021F474 監視処理
void BsMenuMailbox::Trans_Main()
{
    m_Control.UnselectCurrent();
    m_Control.Reset();
    m_NameIndex = -1;
    m_PendingNameIndex = -1;
    m_IsBusy = false;
    m_Choice.m_Window.m_IsCursorRestored = true;
}

// 0x0021F4C4 (name is ours)
bool BsMenuMailbox::MoveLetter(bool* isFull)
{
    *isFull = false;
    for (u32 i = 0; i < PostDragWindow::LETTER_NUM; i++) {
        SvMail* mail = m_Post.GetMail(m_Post.m_FirstSlot + i);
        if (mail == NULL || mail->Func759120()) {
            continue;
        }
        for (u32 j = 0; j < LetterDragWindowBase::LETTER_NUM; j++) {
            SvMail* dst = m_LetterWindow.GetMail(j);
            if (dst != NULL && dst->Func759120()) {
                *dst = *mail;
                mail->Clear();
                UpdateIcon(j);
                UpdateIcon(m_Post.m_FirstSlot + i);
                m_Control.StartReturn(m_LetterWindow.GetNode(j), m_Post.GetNode(m_Post.m_FirstSlot + i));
                return true;
            }
        }
        *isFull = true;
        return false;
    }
    return false;
}

// 0x0021F6F0 手紙移動処理
void BsMenuMailbox::State_LetterMove()
{
    DragIconControl* control = &m_Control;
    if (m_MoveWait > 0) {
        if (--m_MoveWait == 0) {
            control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
        }
        return;
    }
    if (control->m_pFunc == &ButtonActionControl::State_Normal && control->m_pCurrent == NULL) {
        bool isFull;
        if (MoveLetter(&isFull)) {
            m_MoveWait = MOVE_WAIT_NEXT;
        } else if (isFull) {
            Change(&BsMenuMailbox::State_ErrorMessage);
        } else {
            Change(&BsMenuMailbox::State_Main);
        }
    }
}

// 0x0021F7B0 手紙移動処理
void BsMenuMailbox::Trans_LetterMove()
{
    // empty (in the original too)
}

// 0x0021F7B4 (name is ours)
bool BsMenuMailbox::CanDrop(s32, s32)
{
    return false;
}

// 0x0021F7BC エラーメッセージ表示
void BsMenuMailbox::State_ErrorMessage()
{
    if (m_pOwner->IsFinished()) {
        m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        script::Mgr::s_pInstance->m_pTalk->ReleaseRecept();
        Change(&BsMenuMailbox::State_Main);
    }
}

// 0x0021F81C エラーメッセージ表示
void BsMenuMailbox::Trans_ErrorMessage()
{
    SetFile(BsSvMgr::s_ErrorFile);
    SetNumberText(SYS_ERROR_LETTERS_FULL);
    script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
    talk->SetRecept(this);
    talk->SetOpenSound(ERROR_OPEN_SOUND);
    m_pOwner->Next(true);
}

// 0x0021F880 (name is ours)
void BsMenuMailbox::Action_Read()
{
    SvMail* mail = GetMail(m_SelectedIndex);
    if (mail->GetStatus() == SvMail::STATUS_UNREAD) {
        mail->MarkOpened();
        UpdateIcon(m_SelectedIndex);
    }
    BsMenuMgr::OpenLetterMgr(mail, LETTER_MGR_ARG, BsMenuMgr::MENU_LETTER);
    Change(&BsMenuMailbox::State_ChildRegisterWait);
}

// 0x0021F924 手紙終了待ち
void BsMenuMailbox::State_LetterEndWait()
{
    if (BsMenuLetterMgr::s_pInstance == NULL) {
        Change(&BsMenuMailbox::State_Main);
    }
}

// 0x0021F954 手紙終了待ち
void BsMenuMailbox::Trans_LetterEndWait()
{
    // empty (in the original too)
}

// 0x0021F958 (name is ours)
void BsMenuMailbox::Action_Cancel()
{
    Change(&BsMenuMailbox::State_Main);
}

// 0x0021F974 (name is ours)
void BsMenuMailbox::Action_Discard()
{
    GetMail(m_SelectedIndex)->Clear();
    UpdateIcon(m_SelectedIndex);
    SoundMgr::PlaySound(SE_SYS_ERASE, m_Control.GetCurrentPan());
    Change(&BsMenuMailbox::State_Main);
}

// 0x0021FA10 (name is ours)
void BsMenuMailbox::OnDragStart(s32 slot)
{
    if (s_pInstance == NULL) {
        return;
    }
    const bool isPost = s_pInstance->m_Post.IsLetterSlot(slot);
    for (u32 i = 0; i < LetterDragWindowBase::LETTER_NUM; i++) {
        const bool isEmpty = s_pInstance->m_LetterWindow.GetMail(i)->Func759120();
        s_pInstance->m_LetterWindow.SetDropTarget(i, !(isPost && !isEmpty));
    }
}

// 0x0021FA88 選択肢クローズ待ち
void BsMenuMailbox::State_ChoiceCloseWait()
{
    script::ChoiceStandardItem* choice = &m_Choice;
    if (choice->CallIsIdle()) {
        const script::ChoiceItem* item = choice->CallGetChosenItem();
        choice->CallGetCursor();
        (this->*s_Actions[item->m_Data])();
        return;
    }
    if (choice->CallIsWindowClosed() && choice->CallGetCursor() == 0) {
        choice->m_Window.m_IsCursorRestored = false;
    }
}

// 0x0021FB34 選択肢クローズ待ち
void BsMenuMailbox::Trans_ChoiceCloseWait()
{
    // empty (in the original too)
}

// 0x0021FB38 子供メニュー登録待ち
void BsMenuMailbox::State_ChildRegisterWait()
{
    if (BsMenuLetterMgr::s_pInstance != NULL) {
        Change(&BsMenuMailbox::State_LetterEndWait);
    }
}

// 0x0021FB68 子供メニュー登録待ち
void BsMenuMailbox::Trans_ChildRegisterWait()
{
    // empty (in the original too)
}

// 0x0021FB6C slot 0x30
oml::framework::Result BsMenuMailbox::Draw()
{
    m_LetterWindow.LetterDragPostWindow::Draw();
    m_Post.UpdateLoopAnim();
    m_Post.Draw();
    m_NameWindow.Draw();
    m_Choice.Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021FBBC slot 0x0C
oml::framework::Result BsMenuMailbox::Initialize()
{
    m_Post.ReadArchive();
    m_LetterWindow.LetterDragWindowBase::ReadArchive();
    if (!m_NameWindow.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0:
        if (!m_LetterWindow.LetterDragPostWindow::Setup(&m_Post.m_Reader, 0)) {
            return oml::framework::RESULT_RETRY;
        }
        break;
    case 1:
        if (!m_Post.Setup(POST_FIRST_SLOT, &m_LetterWindow.m_Reader, true)) {
            return oml::framework::RESULT_RETRY;
        }
        break;
    case 2:
        m_Control.InitializeDrag();
        m_Control.m_pCanDrop = &BsMenuMailbox::CanDrop;
        m_Control.m_pOnDragStart = &BsMenuMailbox::OnDragStart;
        m_Post.m_Group.m_IsDropEnabled = false;
        m_Post.m_Group.m_IsTapEnabled = true;
        m_Control.AddGroup(&m_Post.m_Group);
        m_Control.AddGroup(&m_LetterWindow.m_Group);
        m_NameWindow.Setup(NULL);
        m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        Start("BsMenuMailbox", s_StateInfos, 9);
        s_pInstance = this;
        break;
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x0021FDA0 slot 0x24
oml::framework::Result BsMenuMailbox::Calc()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuMailbox::State_Out);
        FUN_006ab3f4(true);
    }
    ButtonActionControl* button = &m_Post.m_Button;
    const bool isBusy = m_IsBusy || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    control->DragIconControl::Update();
    const bool isDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                            control->m_IsDragging;
    if (isDisabled) {
        button->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        button->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Post.Update();
    m_LetterWindow.LetterDragPostWindow::Update();
    Call();
    m_Choice.Run();
    m_NameWindow.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021FF88 slot 0x18
oml::framework::Result BsMenuMailbox::Finalize()
{
    m_Post.Finalize();
    m_LetterWindow.LetterDragPostWindow::Finalize();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_Control.Finalize();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021FFEC (name is ours)
SvMail* BsMenuMailbox::GetMail(s32 slot)
{
    if (m_Post.IsLetterSlot(slot)) {
        return m_Post.GetMail(slot);
    }
    if (m_LetterWindow.IsLetterSlot(slot)) {
        return m_LetterWindow.GetMail(slot);
    }
    return NULL;
}

// 0x00220048 (name after the RTTI)
BsMenuMailbox::BsMenuMailbox()
    : m_NameIndex(-1), m_PendingNameIndex(-1), m_SelectedIndex(-1), m_MoveWait(0), m_InitStep(0), m_IsBusy(true),
      m_IsClosed(false)
{
}

// 0x0022011C slot 0x00
// 0x0022010C (deleting dtor)
// 0x007771D4 (thunk 40)
// 0x007771C0 (deleting thunk 40)
// 0x00774C40 (thunk 164)
// 0x00774C2C (deleting thunk 164)
BsMenuMailbox::~BsMenuMailbox()
{
    // (only the members are destroyed)
}

// 0x007EE070
template oml::framework::Process* oml::framework::Process::Create<BsMenuMailbox>();
