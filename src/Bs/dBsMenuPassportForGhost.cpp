#include "Bs/dBsMenuPassportForGhost.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dPassportProfile.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvPlayer.h"

namespace {
// the frame of the passport position
const f32 PASSPORT_POSITION = 0.0f;
// the position of the Close button (ComButton1Lyt::Setup)
const s32 BUTTON_POSITION = 1;

// (inline) the control decides a button or plays its ok animations
DECOMP_ALWAYS_INLINE bool IsControlBusy(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}
} // namespace

// 0x0085394C
const BsMenuPassportForGhost::Info BsMenuPassportForGhost::s_StateInfos[7] = {
    {"PassportDataSet", &BsMenuPassportForGhost::Trans_PassportDataSet, &BsMenuPassportForGhost::State_PassportDataSet},
    {"In", &BsMenuPassportForGhost::Trans_In, &BsMenuPassportForGhost::State_In},
    {"Neutral", &BsMenuPassportForGhost::Trans_Neutral, &BsMenuPassportForGhost::State_Neutral},
    {"Out", &BsMenuPassportForGhost::Trans_Out, &BsMenuPassportForGhost::State_Out},
    {"CommonButtonIn", &BsMenuPassportForGhost::Trans_CommonButtonIn, &BsMenuPassportForGhost::State_CommonButtonIn},
    {"CommonButtonOut", &BsMenuPassportForGhost::Trans_CommonButtonOut, &BsMenuPassportForGhost::State_CommonButtonOut},
    {"Idle", &BsMenuPassportForGhost::Trans_Idle, &BsMenuPassportForGhost::State_Idle},
};

// 0x007F2430
template oml::framework::Process* oml::framework::Process::Create<BsMenuPassportForGhost>();

// 0x0032E050 Idle
void BsMenuPassportForGhost::State_Idle()
{
    // empty (in the original too)
}

// 0x0032E054 Idle
void BsMenuPassportForGhost::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0032E058 Neutral
void BsMenuPassportForGhost::State_Neutral()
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
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuPassportForGhost::State_CommonButtonOut);
    }
    m_Buttons.Update();
    Control1Button* control = &m_Buttons.m_Control;
    if (control->IsSelectingOk()) {
        m_Passport.m_IsSideLocked = true;
        return;
    }
    if (control->IsSelectOkDone()) {
        BsMenuMgr::s_Result = control->GetDecidedIndex();
        Change(&BsMenuPassportForGhost::State_CommonButtonOut);
    }
}

// 0x0032E208 Neutral
void BsMenuPassportForGhost::Trans_Neutral()
{
    m_Passport.m_IsSideLocked = false;
}

// 0x0032E218 PassportDataSet
void BsMenuPassportForGhost::Trans_PassportDataSet()
{
    SetPassportData();
}

// 0x0032E21C (name is ours)
void BsMenuPassportForGhost::SetPassportData()
{
    const SvPlayer* player = BsMenuMgr::s_pPassportPlayer;
    SetPassportProfile(m_Passport, player, PASSPORT_POSITION);
    script::WordFix<33> comment;
    const script::WordCPtrSv text(player->tpcText, 33);
    static_cast<script::IWord&>(comment).Copy(text);
    m_Passport.SetComment(&comment, false);
}

// 0x0032E3EC In
void BsMenuPassportForGhost::State_In()
{
    if (m_Passport.IsInDone()) {
        Change(&BsMenuPassportForGhost::State_CommonButtonIn);
    }
}

// 0x0032E478 In
void BsMenuPassportForGhost::Trans_In()
{
    // (Passport::StartIn, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_In);
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    BsMenuMgr::s_Unknown950D2B = 0;
    SoundMgr::PlaySound(SE_SYS_PRF_OPEN, 0.0f);
}

// 0x0032E5C4 Out
void BsMenuPassportForGhost::State_Out()
{
    if (!m_Passport.IsOutDone()) {
        return;
    }
    BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN_DONE | BsMenuTab::MENU_OUT);
    BsMenuMgr::s_Unknown950D2B = 1;
    Change(&BsMenuPassportForGhost::State_Idle);
    StopSelf();
}

// 0x0032E684 Out
void BsMenuPassportForGhost::Trans_Out()
{
    // (Passport::StartOut, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_Out);
}

// 0x0032E79C CommonButtonIn
void BsMenuPassportForGhost::State_CommonButtonIn()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuPassportForGhost::State_Neutral);
    }
    m_Buttons.Update();
}

// 0x0032E7DC CommonButtonIn
void BsMenuPassportForGhost::Trans_CommonButtonIn()
{
    m_Buttons.m_Control.StartIn();
}

// 0x0032E7E8 CommonButtonOut
void BsMenuPassportForGhost::State_CommonButtonOut()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuPassportForGhost::State_Out);
    }
    m_Buttons.Update();
}

// 0x0032E828 PassportDataSet
void BsMenuPassportForGhost::State_PassportDataSet()
{
    // the comment is shown
    if (m_Passport.m_Comment.m_IsTextChecked == true) {
        Change(&BsMenuPassportForGhost::State_In);
    }
}

// 0x0032E858 CommonButtonOut
void BsMenuPassportForGhost::Trans_CommonButtonOut()
{
    m_Buttons.m_Control.StartOut();
}

// 0x0032E864 slot 0x30
oml::framework::Result BsMenuPassportForGhost::Draw()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Draw();
    m_Buttons.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032E890 slot 0x0C
oml::framework::Result BsMenuPassportForGhost::Initialize()
{
    if (!m_Passport.ReadArchive() || !m_Buttons.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    static_cast<SoPaCaWindowBase&>(m_Passport).Setup();
    m_Buttons.Setup(BUTTON_POSITION);
    Control1Button* control = &m_Buttons.m_Control;
    control->SetDecide(false);
    control->SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    Start("BsMenuPassportForGhost", s_StateInfos, 7);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032E9B4 slot 0x24
oml::framework::Result BsMenuPassportForGhost::Calc()
{
    Call();
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032EA54 slot 0x18
oml::framework::Result BsMenuPassportForGhost::Finalize()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Finalize();
    m_Buttons.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032EA80 (name after the RTTI)
BsMenuPassportForGhost::BsMenuPassportForGhost()
{
    // (only the members and the bases are constructed)
}

// 0x0032EBEC slot 0x00
// 0x0032EB48 (deleting dtor)
// 0x00777C28 (thunk)
// 0x00777B8C (deleting thunk)
BsMenuPassportForGhost::~BsMenuPassportForGhost()
{
    // (only the members are destroyed)
}
