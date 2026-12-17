#include "Bs/dBsMenuSendMailLand.h"

#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvMail.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the first slot of the mailbox in the control (the letters of the player are 0..9)
const u32 POST_FIRST_SLOT = 10;
// all slots of the control
const s32 SLOT_NUM = 20;
// the argument of BsMenuMgr::OpenLetterMgr
const u32 LETTER_MGR_ARG = 1;
} // namespace

// 0x00854158
const BsMenuSendMailLand::ActionFunc BsMenuSendMailLand::s_Actions[3] = {
    &BsMenuSendMailLand::Action_Read,
    &BsMenuSendMailLand::Action_Discard,
    &BsMenuSendMailLand::Action_Cancel,
};

// 0x00854090
const BsMenuSendMailLand::Info BsMenuSendMailLand::s_StateInfos[10] = {
    {"入場", &BsMenuSendMailLand::Trans_In, &BsMenuSendMailLand::State_In},
    {"退場", &BsMenuSendMailLand::Trans_Out, &BsMenuSendMailLand::State_Out},
    {"ボタン入場", &BsMenuSendMailLand::Trans_ButtonIn, &BsMenuSendMailLand::State_ButtonIn},
    {"ボタン退場", &BsMenuSendMailLand::Trans_ButtonOut, &BsMenuSendMailLand::State_ButtonOut},
    {"監視処理", &BsMenuSendMailLand::Trans_Main, &BsMenuSendMailLand::State_Main},
    {"配送待機", &BsMenuSendMailLand::Trans_DeliveryWait, &BsMenuSendMailLand::State_DeliveryWait},
    {"選択肢クローズ待ち", &BsMenuSendMailLand::Trans_ChoiceCloseWait, &BsMenuSendMailLand::State_ChoiceCloseWait},
    {"子供メニュー登録待ち", &BsMenuSendMailLand::Trans_ChildRegisterWait, &BsMenuSendMailLand::State_ChildRegisterWait},
    {"手紙終了待ち", &BsMenuSendMailLand::Trans_LetterEndWait, &BsMenuSendMailLand::State_LetterEndWait},
    {"何もしない", &BsMenuSendMailLand::Trans_None, &BsMenuSendMailLand::State_None},
};

// (inline) the letter of a slot
DECOMP_ALWAYS_INLINE SvMail* BsMenuSendMailLand::GetMail(s32 slot)
{
    if (m_Post.IsLetterSlot(slot)) {
        return m_Post.GetMail(slot);
    }
    if (m_LetterWindow.IsLetterSlot(slot)) {
        return m_LetterWindow.GetMail(slot);
    }
    return NULL;
}

// (inline) the letters that cannot be sent are disabled
DECOMP_ALWAYS_INLINE void BsMenuSendMailLand::DisableUnsendableLetters()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        const SvMail* mail = GetMail(i);
        if (!mail->Func759120() && (!mail->Func7590D4() || mail->IsReceiverInOtherTown() || mail->Func7590C0() ||
                                    mail->GetStatus() == SvMail::STATUS_UNREAD)) {
            m_LetterWindow.SetLetterDisabled(i, true);
        }
    }
}

// 0x001BB9D4 配送待機
void BsMenuSendMailLand::Trans_DeliveryWait()
{
    SendTownMail(m_PlacedMask);
}

// 0x002DEAA4 入場
void BsMenuSendMailLand::State_In()
{
    if (m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait &&
        !m_Post.m_IsBusy) {
        Change(&BsMenuSendMailLand::State_ButtonIn);
    }
}

// 0x002DEB18 入場
void BsMenuSendMailLand::Trans_In()
{
    m_LetterWindow.RequestIn();
    m_Post.StartIn();
}

// 0x002DEB34 (name is ours)
void BsMenuSendMailLand::UpdateIcon(s32 slot)
{
    if (m_Post.IsLetterSlot(slot)) {
        if (m_pPostEntries[m_Post.GetLetterIndex(slot)] != NULL) {
            m_Post.SetMail(slot, m_pPostEntries[m_Post.GetLetterIndex(slot)]->pMail);
        } else {
            m_Post.SetMail(slot, NULL);
        }
        return;
    }
    if (!m_LetterWindow.IsLetterSlot(slot)) {
        return;
    }
    if (m_PlacedMask & (1 << m_LetterWindow.GetLetterIndex(slot))) {
        m_LetterWindow.SetLetterVisible(slot, false);
        return;
    }
    m_LetterWindow.SetLetterVisible(slot, true);
    m_LetterWindow.UpdateLetterIcon(slot);
}

// 0x002DEC28 退場
void BsMenuSendMailLand::State_Out()
{
    if (m_LetterWindow.::state::Mode<LetterDragPostWindow>::GetState() == &LetterDragPostWindow::State_Wait &&
        !m_Post.m_IsBusy) {
        Stop();
        Change(&BsMenuSendMailLand::State_None);
    }
}

// 0x002DECA8 何もしない
void BsMenuSendMailLand::State_None()
{
    // empty (in the original too)
}

// 0x002DECAC 監視処理
void BsMenuSendMailLand::State_Main()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuSendMailLand::State_Out);
        return;
    }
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
            MoveLetter();
            control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
            m_Post.SetOkDisabled(m_PlacedMask == 0);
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
        Change(&BsMenuSendMailLand::State_ChoiceCloseWait);
        return;
    }
    if (m_Post.m_Button.IsSelectOkDone()) {
        m_IsBusy = true;
        if (m_Post.IsBackDecided()) {
            BsMenuMgr::s_Result = false;
            Change(&BsMenuSendMailLand::State_ButtonOut);
        } else {
            Change(&BsMenuSendMailLand::State_DeliveryWait);
        }
    }
}

// 0x002DF0A0 何もしない
void BsMenuSendMailLand::Trans_None()
{
    // empty (in the original too)
}

// 0x002DF0A4 監視処理
void BsMenuSendMailLand::Trans_Main()
{
    m_Control.UnselectCurrent();
    m_Control.Reset();
    m_NameIndex = -1;
    m_PendingNameIndex = -1;
    m_IsBusy = false;
    m_Post.SetOkDisabled(m_PlacedMask == 0);
}

// 0x002DF100 ボタン入場
void BsMenuSendMailLand::State_ButtonIn()
{
    if (!m_Post.m_IsBusy) {
        Change(&BsMenuSendMailLand::State_Main);
    }
}

// 0x002DF130 (name is ours)
bool BsMenuSendMailLand::CanDrop(s32, s32)
{
    return false;
}

// 0x002DF138 ボタン退場
void BsMenuSendMailLand::State_ButtonOut()
{
    if (!m_Post.m_IsBusy) {
        Change(&BsMenuSendMailLand::State_Out);
    }
}

// 0x002DF168 ボタン退場
void BsMenuSendMailLand::Trans_ButtonOut()
{
    m_Post.StartButtonOut();
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
}

// 0x002DF1A0 (name is ours)
void BsMenuSendMailLand::Action_Read()
{
    SvMail* mail = GetMail(m_SelectedIndex);
    if (mail->GetStatus() == SvMail::STATUS_UNREAD) {
        mail->MarkOpened();
        UpdateIcon(m_SelectedIndex);
    }
    BsMenuMgr::OpenLetterMgr(mail, LETTER_MGR_ARG, BsMenuMgr::MENU_LETTER);
    Change(&BsMenuSendMailLand::State_ChildRegisterWait);
}

// 0x002DF248 手紙終了待ち
void BsMenuSendMailLand::State_LetterEndWait()
{
    if (BsMenuLetterMgr::s_pInstance == NULL) {
        m_Control.UnselectCurrent();
        m_Control.Reset();
        Change(&BsMenuSendMailLand::State_Main);
    }
}

// 0x002DF294 手紙終了待ち
void BsMenuSendMailLand::Trans_LetterEndWait()
{
    // empty (in the original too)
}

// 0x002DF298 (name is ours)
void BsMenuSendMailLand::Action_Cancel()
{
    Change(&BsMenuSendMailLand::State_Main);
}

// 0x002DF2B4 (name is ours)
void BsMenuSendMailLand::Action_Discard()
{
    GetMail(m_SelectedIndex)->Clear();
    if (m_Post.IsLetterSlot(m_SelectedIndex)) {
        Entry** entry = &m_pPostEntries[m_Post.GetLetterIndex(m_SelectedIndex)];
        m_PlacedMask &= ~(1 << (*entry)->index);
        (*entry)->postSlot = -1;
        *entry = NULL;
    }
    UpdateIcon(m_SelectedIndex);
    SoundMgr::PlaySound(SE_SYS_ERASE, m_Control.GetCurrentPan());
    Change(&BsMenuSendMailLand::State_Main);
}

// 0x002DF3B0 子供メニュー登録待ち
void BsMenuSendMailLand::State_ChildRegisterWait()
{
    if (BsMenuLetterMgr::s_pInstance != NULL) {
        Change(&BsMenuSendMailLand::State_LetterEndWait);
    }
}

// 0x002DF3E0 選択肢クローズ待ち
void BsMenuSendMailLand::State_ChoiceCloseWait()
{
    script::ChoiceStandardItem* choice = &m_Choice;
    if (choice->CallIsIdle()) {
        const script::ChoiceItem* item = choice->CallGetChosenItem();
        choice->CallGetCursor();
        (this->*s_Actions[item->m_Data])();
    }
}

// 0x002DF454 子供メニュー登録待ち
void BsMenuSendMailLand::Trans_ChildRegisterWait()
{
    // empty (in the original too)
}

// 0x002DF458 選択肢クローズ待ち
void BsMenuSendMailLand::Trans_ChoiceCloseWait()
{
    // empty (in the original too)
}

// 0x002DF45C 配送待機
void BsMenuSendMailLand::State_DeliveryWait()
{
    if (UpdateTownMailSend()) {
        BsMenuMgr::s_Result = true;
        Change(&BsMenuSendMailLand::State_ButtonOut);
    }
}

// 0x002DF498 slot 0x30
oml::framework::Result BsMenuSendMailLand::Draw()
{
    m_LetterWindow.LetterDragPostWindow::Draw();
    m_Post.Draw();
    m_NameWindow.Draw();
    m_Choice.Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DF4DC slot 0x0C
oml::framework::Result BsMenuSendMailLand::Initialize()
{
    bool isRead = m_Post.ReadArchive();
    isRead &= m_LetterWindow.LetterDragWindowBase::ReadArchive();
    if (!(m_NameWindow.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0:
        if (!m_LetterWindow.LetterDragPostWindow::Setup(&m_Post.m_Reader, LetterDragPostWindow::KIND_SENT)) {
            return oml::framework::RESULT_RETRY;
        }
        break;
    case 1:
        if (!m_Post.Setup(POST_FIRST_SLOT, &m_LetterWindow.m_Reader, false)) {
            return oml::framework::RESULT_RETRY;
        }
        m_Post.SetOkDisabled(true);
        break;
    case 2:
        m_Control.InitializeDrag();
        m_Control.m_pCanDrop = &BsMenuSendMailLand::CanDrop;
        m_LetterWindow.m_Group.m_IsTapEnabled = true;
        m_Post.m_Group.m_IsTapEnabled = true;
        m_Control.AddGroup(&m_LetterWindow.m_Group);
        m_Control.AddGroup(&m_Post.m_Group);
        m_NameWindow.Setup(NULL);
        m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        for (u32 i = 0; i < LETTER_NUM; i++) {
            m_Entries[i].index = i;
            m_Entries[i].pMail = m_LetterWindow.GetMail(i);
            m_Entries[i].postSlot = -1;
        }
        for (u32 i = 0; i < LETTER_NUM; i++) {
            m_pPostEntries[i] = NULL;
        }
        DisableUnsendableLetters();
        Start("BsMenuSendMailLand", s_StateInfos, 10);
        break;
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x002DF814 slot 0x24
oml::framework::Result BsMenuSendMailLand::Calc()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuSendMailLand::State_Out);
        m_IsBusy = true;
        FUN_006ab3f4(true);
        BsMenuMgr::s_Result = false;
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
    m_NameWindow.Update();
    m_Choice.Run();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DFA20 slot 0x18
oml::framework::Result BsMenuSendMailLand::Finalize()
{
    m_Post.Finalize();
    m_LetterWindow.LetterDragPostWindow::Finalize();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_Control.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DFA64 (name is ours)
void BsMenuSendMailLand::MoveLetter()
{
    const s32 src = m_Control.GetCurrentIndex();
    const s32 dst = m_Control.GetDropTargetIndex();
    if (m_LetterWindow.IsLetterSlot(src)) {
        if (m_LetterWindow.IsLetterSlot(dst)) {
            // two letters of the player are swapped (with their places in the mailbox)
            SvMail mail;
            Entry* a = &m_Entries[src];
            Entry* b = &m_Entries[dst];
            mail = *a->pMail;
            *a->pMail = *b->pMail;
            *b->pMail = mail;
            const s32 postSlot = b->postSlot;
            b->postSlot = a->postSlot;
            a->postSlot = postSlot;
            if (b->postSlot != -1) {
                m_pPostEntries[b->postSlot] = b;
            }
            if (a->postSlot != -1) {
                m_pPostEntries[a->postSlot] = a;
            }
            const u16 mask = m_PlacedMask;
            const bool isSrcPlaced = (mask & (1 << src)) != 0;
            const bool isDstPlaced = (mask & (1 << dst)) != 0;
            m_PlacedMask = isSrcPlaced ? mask | (1 << dst) : mask & ~(1 << dst);
            m_PlacedMask = isDstPlaced ? m_PlacedMask | (1 << src) : m_PlacedMask & ~(1 << src);
        } else {
            Entry** post = &m_pPostEntries[m_Post.GetLetterIndex(dst)];
            if (*post != NULL) {
                // the letter takes the place of the one in the mailbox slot
                SvMail mail;
                mail = *m_Entries[src].pMail;
                *m_Entries[src].pMail = *m_Entries[(*post)->index].pMail;
                *m_Entries[(*post)->index].pMail = mail;
            } else {
                // the letter is placed into the mailbox
                *post = &m_Entries[src];
                m_Entries[src].postSlot = m_Post.GetLetterIndex(dst);
                m_PlacedMask |= 1 << src;
            }
            goto update;
        }
    } else if (m_Post.IsLetterSlot(dst)) {
        // two mailbox slots are swapped
        const u32 srcIndex = m_Post.GetLetterIndex(src);
        const u32 dstIndex = m_Post.GetLetterIndex(dst);
        if (m_pPostEntries[srcIndex] != NULL) {
            m_pPostEntries[srcIndex]->postSlot = dstIndex;
        }
        if (m_pPostEntries[dstIndex] != NULL) {
            m_pPostEntries[dstIndex]->postSlot = srcIndex;
        }
        Entry* entry = m_pPostEntries[srcIndex];
        m_pPostEntries[srcIndex] = m_pPostEntries[dstIndex];
        m_pPostEntries[dstIndex] = entry;
        goto update;
    } else {
        // a letter of the mailbox goes back to the letters of the player
        const u32 index = m_pPostEntries[m_Post.GetLetterIndex(src)]->index;
        SvMail mail;
        Entry* target = &m_Entries[dst];
        mail = *target->pMail;
        if (index == static_cast<u32>(dst)) {
            m_PlacedMask &= ~(1 << dst);
            m_pPostEntries[target->postSlot] = NULL;
            target->postSlot = -1;
        } else if (mail.Func759120()) {
            m_PlacedMask &= ~(1 << index);
            Entry* entry = &m_Entries[index];
            *target->pMail = *entry->pMail;
            *entry->pMail = mail;
            m_pPostEntries[entry->postSlot] = NULL;
            entry->postSlot = -1;
        } else if (m_PlacedMask & (1 << dst)) {
            m_PlacedMask &= ~(1 << dst);
            Entry* entry = &m_Entries[index];
            *target->pMail = *entry->pMail;
            *entry->pMail = mail;
            m_pPostEntries[target->postSlot] = entry;
            m_pPostEntries[m_Post.GetLetterIndex(src)] = NULL;
            entry->postSlot = target->postSlot;
            target->postSlot = -1;
        } else {
            Entry* entry = &m_Entries[index];
            *target->pMail = *entry->pMail;
            *entry->pMail = mail;
        }
    }
update:
    for (s32 i = 0; i < SLOT_NUM; i++) {
        UpdateIcon(i);
    }
    DisableUnsendableLetters();
}

// 0x002DFF2C (name after the RTTI)
BsMenuSendMailLand::BsMenuSendMailLand()
    : m_PlacedMask(0), m_NameIndex(-1), m_PendingNameIndex(-1), m_SelectedIndex(0), m_InitStep(0), m_IsBusy(true)
{
}

// 0x002DFFEC slot 0x00
// 0x002DFFDC (deleting dtor)
// 0x007779D0 (thunk)
// 0x007779BC (deleting thunk)
BsMenuSendMailLand::~BsMenuSendMailLand()
{
    // (only the members are destroyed)
}

// 0x007F142C
template oml::framework::Process* oml::framework::Process::Create<BsMenuSendMailLand>();
