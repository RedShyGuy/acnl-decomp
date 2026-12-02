#include "Bs/dBsMenuPassportForFriend.h"

#include <cstring>

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuFriendChat.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dNetGameMgr.h"
#include "Other/dComDialogA.h"
#include "Other/dControl2Button.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBestFriendList.h"

namespace {
// the frame of the passport position
const f32 PASSPORT_POSITION = 0.0f;
// the bits of SvBestFriend::flags
const u8 BEST_FRIEND_FLAG_NAME = 1 << 0;
const u8 BEST_FRIEND_FLAG_DREAM_ADDRESS = 1 << 1;

// (inline) the control decides a button or plays its ok animations
DECOMP_ALWAYS_INLINE bool IsControlBusy(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline) the common dialog that the friend has been removed
DECOMP_ALWAYS_INLINE void SetRemovedDialog(const SvPersonalId* friendId)
{
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.labels[0] = SYS_2D_UI_BEST_FRIEND_REMOVED;
    g_CommonDialogArg.labels[3] = SYS_2D_UI_BUTTON_CLOSE;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
    g_CommonDialogArg.pPerson = friendId;
}
} // namespace

// 0x00951019
u8 BsMenuPassportForFriend::s_IsOpen;

// 0x008537FC
const BsMenuPassportForFriend::Info BsMenuPassportForFriend::s_StateInfos[11] = {
    {"PassportDataSet", &BsMenuPassportForFriend::Trans_PassportDataSet, &BsMenuPassportForFriend::State_PassportDataSet},
    {"In", &BsMenuPassportForFriend::Trans_In, &BsMenuPassportForFriend::State_In},
    {"Neutral", &BsMenuPassportForFriend::Trans_Neutral, &BsMenuPassportForFriend::State_Neutral},
    {"Out", &BsMenuPassportForFriend::Trans_Out, &BsMenuPassportForFriend::State_Out},
    {"DialogIn", &BsMenuPassportForFriend::Trans_DialogIn, &BsMenuPassportForFriend::State_DialogIn},
    {"Dialog", &BsMenuPassportForFriend::Trans_Dialog, &BsMenuPassportForFriend::State_Dialog},
    {"SetNextDialog", &BsMenuPassportForFriend::Trans_SetNextDialog, &BsMenuPassportForFriend::State_SetNextDialog},
    {"DeleteFriend", &BsMenuPassportForFriend::Trans_DeleteFriend, &BsMenuPassportForFriend::State_DeleteFriend},
    {"CommonButtonIn", &BsMenuPassportForFriend::Trans_CommonButtonIn, &BsMenuPassportForFriend::State_CommonButtonIn},
    {"CommonButtonOut", &BsMenuPassportForFriend::Trans_CommonButtonOut, &BsMenuPassportForFriend::State_CommonButtonOut},
    {"Idle", &BsMenuPassportForFriend::Trans_Idle, &BsMenuPassportForFriend::State_Idle},
};

// 0x007F27F8
template oml::framework::Process* oml::framework::Process::Create<BsMenuPassportForFriend>();

// 0x00333FE4 Idle
void BsMenuPassportForFriend::State_Idle()
{
    // empty (in the original too)
}

// 0x00333FE8 Idle
void BsMenuPassportForFriend::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00333FEC Dialog
void BsMenuPassportForFriend::State_Dialog()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    const u8 result = BsMenuMgr::s_Result;
    if (result == Control2Button::BUTTON_LEFT) {
        if (m_pNoState != NULL) {
            Change(m_pNoState);
        }
    } else if (result == Control2Button::BUTTON_RIGHT) {
        if (m_pYesState != NULL) {
            Change(m_pYesState);
        }
    }
}

// 0x003340A0 Dialog
void BsMenuPassportForFriend::Trans_Dialog()
{
    // empty (in the original too)
}

// 0x003340A4 Neutral
void BsMenuPassportForFriend::State_Neutral()
{
    if (IsControlBusy(m_Passport.m_ProfileControl) || IsControlBusy(m_Passport.m_Comment.m_Control) ||
        IsControlBusy(m_Passport.m_BadgeControl)) {
        return;
    }
    if (m_Passport.IsBadgeSelected()) {
        return;
    }
    if (m_Passport.GetState() != &Passport::State_NeutralProfile &&
        m_Passport.GetState() != &Passport::State_NeutralBadge) {
        return;
    }
    m_Buttons.Update();
    Control2Button* control = &m_Buttons.m_Control;
    if (control->IsSelectingOk()) {
        m_Passport.m_IsSideLocked = true;
        return;
    }
    if (!control->IsSelectOkDone()) {
        return;
    }
    const u8 button = control->GetDecidedIndex();
    BsMenuMgr::s_Result = button;
    if (button == Control2Button::BUTTON_LEFT) {
        Change(&BsMenuPassportForFriend::State_CommonButtonOut);
    } else if (button == Control2Button::BUTTON_RIGHT) {
        // asks whether the friend is removed
        g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
        g_CommonDialogArg.labels[3] = SYS_2D_UI_BEST_FRIEND_REMOVE;
        g_CommonDialogArg.pFile = "SYS_2D_UI";
        g_CommonDialogArg.labels[0] = SYS_2D_UI_BEST_FRIEND_REMOVE_CONFIRM;
        g_CommonDialogArg.labels[1] = SYS_2D_UI_BEST_FRIEND_LEAVE;
        g_CommonDialogArg.isCentered = true;
        g_CommonDialogArg.isLast = true;
        g_CommonDialogArg.isIconShown = false;
        g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
        g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
        g_CommonDialogArg.pPerson = &m_FriendId;
        m_pYesState = &BsMenuPassportForFriend::State_DeleteFriend;
        m_pNoState = &BsMenuPassportForFriend::State_Neutral;
        Change(&BsMenuPassportForFriend::State_DialogIn);
    }
}

// 0x003342E0 Neutral
void BsMenuPassportForFriend::Trans_Neutral()
{
    Control2Button* control = &m_Buttons.m_Control;
    control->Reset();
    control->UnselectActive();
    m_Passport.m_IsSideLocked = false;
}

// 0x0033431C PassportDataSet
void BsMenuPassportForFriend::Trans_PassportDataSet()
{
    SetPassportData();
}

// 0x00334320 (name is ours)
void BsMenuPassportForFriend::SetPassportData()
{
    const s32 index = g_BestFriendIndex;
    GetSharedData();
    const SvBestFriend* entry = SvGetBestFriendList()->GetFriend(index);
    const SvPersonalId* friendId = &entry->personalId;
    if (!friendId->IsValid()) {
        return;
    }
    m_Passport.SetPosition(PASSPORT_POSITION);
    m_Passport.SetCountry(&friendId->tpcCountry);
    m_Passport.SetPlayerName(friendId, (entry->flags & BEST_FRIEND_FLAG_NAME) != 0);
    m_Passport.SetTownName(friendId);
    m_Passport.SetBirthday(&entry->birthMonth);
    m_Passport.SetStarSign(&entry->birthMonth);
    m_Passport.SetDreamAddress(&entry->dreamCode, (entry->flags & BEST_FRIEND_FLAG_DREAM_ADDRESS) != 0);
    u32 registration;
    std::memcpy(&registration, &entry->yearRegistered, sizeof(registration));
    m_Passport.SetRegistration(registration);
    m_Passport.SetGender(!friendId->playerData.gender);
    m_Passport.SetPhoto(&entry->hasTpcPic, !friendId->playerData.gender);
    m_Passport.SetBadges(entry->badges);
    script::WordFix<33> comment;
    const script::WordCPtrSv text(entry->tpcText, 33);
    static_cast<script::IWord&>(comment).Copy(text);
    m_Passport.SetComment(&comment, false);
    netgame::ClearPersonalId(&m_FriendId);
    netgame::AssignPersonalId(&m_FriendId, friendId);
}

// 0x00334530 DialogIn
void BsMenuPassportForFriend::State_DialogIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuPassportForFriend::State_Dialog);
    }
}

// 0x0033455C In
void BsMenuPassportForFriend::State_In()
{
    if (m_Passport.IsInDone()) {
        Change(&BsMenuPassportForFriend::State_CommonButtonIn);
    }
    m_Buttons.Update();
}

// 0x003345F8 DialogIn
void BsMenuPassportForFriend::Trans_DialogIn()
{
    if (BsCommonDialog::GetInstance() == NULL) {
        BsMenuMgr::Func6D406C(true);
    }
    m_Passport.m_IsSideLocked = true;
}

// 0x00334624 In
void BsMenuPassportForFriend::Trans_In()
{
    // (Passport::StartIn, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_In);
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    BsMenuMgr::s_Unknown950D2B = 0;
    SoundMgr::PlaySound(SE_SYS_PRF_OPEN, 0.0f);
}

// 0x00334770 Out
void BsMenuPassportForFriend::State_Out()
{
    if (m_Passport.IsOutDone()) {
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN_DONE | BsMenuTab::MENU_OUT);
        BsMenuMgr::s_Unknown950D2B = 1;
        Change(&BsMenuPassportForFriend::State_Idle);
        StopSelf();
    }
    m_Buttons.Update();
}

// 0x0033483C Out
void BsMenuPassportForFriend::Trans_Out()
{
    // (Passport::StartOut, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_Out);
}

// 0x00334954 DeleteFriend
void BsMenuPassportForFriend::State_DeleteFriend()
{
    // the removal has been sent
    if (netgame::NetGameMgr::s_pInstance->m_FriendListMgr.ProcessSendStatus()) {
        SetRemovedDialog(&m_FriendId);
        m_pYesState = &BsMenuPassportForFriend::State_CommonButtonOut;
        Change(&BsMenuPassportForFriend::State_DialogIn);
    }
}

// 0x003349F8 DeleteFriend
void BsMenuPassportForFriend::Trans_DeleteFriend()
{
    netgame::NetGameMgr::s_pInstance->m_FriendListMgr.RemoveBestFriend(g_BestFriendIndex);
}

// 0x00334A1C SetNextDialog
void BsMenuPassportForFriend::State_SetNextDialog()
{
    SetRemovedDialog(&m_FriendId);
    m_pYesState = &BsMenuPassportForFriend::State_CommonButtonOut;
    Change(&BsMenuPassportForFriend::State_DialogIn);
}

// 0x00334A9C SetNextDialog
void BsMenuPassportForFriend::Trans_SetNextDialog()
{
    // empty (in the original too)
}

// 0x00334AA0 CommonButtonIn
void BsMenuPassportForFriend::State_CommonButtonIn()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuPassportForFriend::State_Neutral);
    }
    m_Buttons.Update();
}

// 0x00334AE0 CommonButtonIn
void BsMenuPassportForFriend::Trans_CommonButtonIn()
{
    m_Buttons.m_Control.StartIn();
}

// 0x00334AEC CommonButtonOut
void BsMenuPassportForFriend::State_CommonButtonOut()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuPassportForFriend::State_Out);
    }
    m_Buttons.Update();
}

// 0x00334B2C PassportDataSet
void BsMenuPassportForFriend::State_PassportDataSet()
{
    // the comment is shown
    if (m_Passport.m_Comment.m_IsTextChecked == true) {
        Change(&BsMenuPassportForFriend::State_In);
    }
}

// 0x00334B5C CommonButtonOut
void BsMenuPassportForFriend::Trans_CommonButtonOut()
{
    m_Buttons.m_Control.StartOut();
}

// 0x00334B68 slot 0x30
oml::framework::Result BsMenuPassportForFriend::Draw()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Draw();
    m_Buttons.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00334B94 slot 0x0C
oml::framework::Result BsMenuPassportForFriend::Initialize()
{
    if (!m_Passport.ReadArchive() || !m_Buttons.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    static_cast<SoPaCaWindowBase&>(m_Passport).Setup();
    m_Buttons.Setup();
    Control2Button* control = &m_Buttons.m_Control;
    control->SetText(SYS_2D_UI_BUTTON_CLOSE, SYS_2D_UI_BUTTON_ERASE, "SYS_2D_UI");
    control->SetDecide(false, true);
    Start("BsMenuPassportForFriend", s_StateInfos, 11);
    s_IsOpen = true;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00334CD0 slot 0x24
oml::framework::Result BsMenuPassportForFriend::Calc()
{
    Call();
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00334D70 slot 0x18
oml::framework::Result BsMenuPassportForFriend::Finalize()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Finalize();
    m_Buttons.Finalize();
    s_IsOpen = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00334DAC (name after the RTTI)
BsMenuPassportForFriend::BsMenuPassportForFriend() : m_pYesState(NULL), m_pNoState(NULL)
{
}

// 0x00334F3C slot 0x00
// 0x00334E94 (deleting dtor)
// 0x00777DD0 (thunk)
// 0x00777D30 (deleting thunk)
BsMenuPassportForFriend::~BsMenuPassportForFriend()
{
    // (only the members are destroyed)
}
