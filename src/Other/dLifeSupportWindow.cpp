#include "Other/dLifeSupportWindow.h"
#include "Bs/dBsTimeBelWindow.h"

#include "Bs/dBsMenuPassport.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "script/dScriptExtern.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"

namespace {
// the size of the command caches of both layouts
const u32 CMD_CACHE_SIZE = 0x7000;
// the argument of the sound state functions (as in BsMenuCatalog: the coupons)

// (inline) the button looks chosen and takes no input
inline void ShowChosen(ButtonActionNode& node)
{
    node.m_IsPressed = true;
    node.Animate(node.m_TouchOk, true);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
    node.m_IsActive = false;
}

// (inline) whether a stamp of the list is waiting to be shown
inline bool HasNewStamp(const ContentList& list)
{
    for (u32 i = 0; i < ContentList::ITEM_NUM; i++) {
        if (list.m_IsNewStamp[i]) {
            return true;
        }
    }
    return false;
}

// (inline) a bit of the flags of the player (the original tests it with a shift, which a bitfield does not give)
inline u32 TestFlagBit(const SvPlayerFlags* flags, u32 byte, u16 bit)
{
    return (reinterpret_cast<const u8*>(flags)[byte] >> bit) & 1;
}
} // namespace

// 0x0095436C
LifeSupportSetting g_LifeSupportSetting = {"plife_00", "plifeT_00", -1};

// 0x0087AEB0
const LifeSupportWindow::Info LifeSupportWindow::s_StateInfos[8] = {
    {"Idle", &LifeSupportWindow::Trans_Idle, &LifeSupportWindow::State_Idle},
    {"In", &LifeSupportWindow::Trans_In, &LifeSupportWindow::State_In},
    {"ExplainWait", &LifeSupportWindow::Trans_ExplainWait, &LifeSupportWindow::State_ExplainWait},
    {"Stamp Demo", &LifeSupportWindow::Trans_StampDemo, &LifeSupportWindow::State_StampDemo},
    {"Neutral", &LifeSupportWindow::Trans_Neutral, &LifeSupportWindow::State_Neutral},
    {"Out", &LifeSupportWindow::Trans_Out, &LifeSupportWindow::State_Out},
    {"ExplainIn", &LifeSupportWindow::Trans_ExplainIn, &LifeSupportWindow::State_ExplainIn},
    {"ExplainOut", &LifeSupportWindow::Trans_ExplainOut, &LifeSupportWindow::State_ExplainOut},
};

// 0x002CE45C Idle
void LifeSupportWindow::State_Idle()
{
    // empty (in the original too)
}

// 0x002CE460 Idle
void LifeSupportWindow::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002CE464 slot 0x20
// 0x0077679C (thunk)
void LifeSupportWindow::Update()
{
    Call();
    // (resets an invalid choice; the result is not used)
    IsInitiativeSelected();
}

// 0x002CE4FC (name is ours)
__declspec(noinline) bool LifeSupportWindow::IsInitiativeSelected()
{
    LifeSupportSetting& setting = g_LifeSupportSetting;
    if (setting.selected != -1) {
        SvPlayer* player = SvGetCurrentPlayer();
        s32 none = -1;
        if (player != NULL) {
            const u32 id = player->initiative.GetInitiative(setting.selected);
            if (id != 0 && id < SvInitiative::NUM) {
                return true;
            }
        }
        setting.selected = none;
    }
    return false;
}

// 0x002CF014 slot 0x0C
// 0x00776764 (thunk)
void LifeSupportWindow::StartIn()
{
    Change(&LifeSupportWindow::State_In);
}

// 0x002CE7B4 Neutral
void LifeSupportWindow::Trans_Neutral()
{
    m_List.m_Control.SetFlags(ButtonActionControl::DISABLED, false);
    m_IsDecided = false;
}

// 0x0071FE5C (copy in the area of the inline functions; the original calls it)
// 0x00776BC0 (thunk)
bool LifeSupportWindow::IsInDone() const
{
    return !IsState(&LifeSupportWindow::State_In) && !IsState(&LifeSupportWindow::State_StampDemo);
}

// 0x002CE868 In
void LifeSupportWindow::Trans_In()
{
    m_List.SetupItems();
    m_List.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    if (IsInitiativeSelected()) {
        const s32 selected = g_LifeSupportSetting.selected;
        nw::lyt::Pane* cursor = m_List.m_pCursor;
        if (cursor->m_pParent != NULL) {
            cursor->m_pParent->RemoveChild(cursor);
        }
        m_List.m_ButtonPanes[selected]->PrependChild(m_List.m_pCursor);
        m_List.m_Layout.Animate();
        m_List.m_Control.UnselectActive();
        m_List.m_Control.ButtonActionControl::Reset();
        if (static_cast<u32>(g_LifeSupportSetting.selected) < static_cast<u32>(m_List.GetButtonNum())) {
            ShowChosen(m_List.m_Buttons[g_LifeSupportSetting.selected]);
            m_List.m_Layout.Animate();
        }
    }
    if (BsTimeBelWindow::IsMoneyShown()) {
        g_SavedMoneyKind = BsTimeBelWindow::GetMoneyKind();
        BsTimeBelWindow::ChangeMoney(BsTimeBelWindow::MONEY_KIND_MEOW_COUPONS);
    } else {
        BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_MEOW_COUPONS);
    }
    if (g_Unknown954378 != 0) {
        m_List.m_InOut.SetInEnd();
        m_List.m_InOut.m_State = InOutAnimation::STATE_IN;
        if (IsInitiativeSelected()) {
            m_Explain.SetInitiative(g_LifeSupportSetting.selected);
            m_Explain.SetInEnd();
        }
        return;
    }
    m_List.StartAnimation(InOutWindow::ANIM_IN);
    if (IsInitiativeSelected()) {
        m_Explain.SetInitiative(g_LifeSupportSetting.selected);
        m_Explain.StartAnimation(InOutWindow::ANIM_IN);
    }
}

// 0x002CEF1C ExplainOut
void LifeSupportWindow::State_ExplainOut()
{
    if (m_Explain.UpdateAnimation()) {
        Change(&LifeSupportWindow::State_Out);
    }
}

// 0x002CED10 Out
void LifeSupportWindow::State_Out()
{
    bool isDone;
    if (g_Unknown954378 != 0) {
        isDone = m_List.m_InOut.Update();
    } else {
        isDone = m_List.UpdateAnimation() & m_Explain.UpdateAnimation();
    }
    if (!isDone) {
        return;
    }
    if (g_SavedMoneyKind != BsTimeBelWindow::MONEY_KIND_NONE) {
        BsTimeBelWindow::ChangeMoney(g_SavedMoneyKind);
        g_SavedMoneyKind = BsTimeBelWindow::MONEY_KIND_NONE;
    } else {
        BsTimeBelWindow::HideMoney();
    }
    Change(&LifeSupportWindow::State_Idle);
}

// 0x002CE7CC In
void LifeSupportWindow::State_In()
{
    bool isDone;
    if (g_Unknown954378 != 0) {
        isDone = m_List.m_InOut.Update();
        if (IsInitiativeSelected()) {
            isDone &= m_Explain.m_InOut.Update();
        }
    } else {
        isDone = m_List.UpdateAnimation();
        if (IsInitiativeSelected()) {
            isDone &= m_Explain.UpdateAnimation();
        }
    }
    if (isDone) {
        Change(&LifeSupportWindow::State_ExplainWait);
    }
}

// 0x002CEDA4 ExplainIn
void LifeSupportWindow::Trans_ExplainIn()
{
    m_Explain.StartAnimation(InOutWindow::ANIM_IN);
}

// 0x002CEDB4 Stamp Demo
void LifeSupportWindow::Trans_StampDemo()
{
    ContentList& list = m_List;
    for (u32 i = 0; i < ContentList::ITEM_NUM; i++) {
        if (list.m_IsNewStamp[i]) {
            list.m_Layout.BindAnimation(&list.m_StampAnim, list.m_StampGroups[i], false);
            (&list.m_StampAnim)->FrameCtrl::SetFrame(0.0f);
            list.m_Layout.Animate();
        }
    }
    if (IsInitiativeSelected()) {
        LifeSupportExplainWindow* explain = &m_Explain;
        if (explain->m_IsNewStamp) {
            explain->m_Layout.BindAnimation(&explain->m_StampAnim, explain->m_pStampGroup, false);
            explain->m_StampAnim.SetFrame(0.0f);
            explain->m_Layout.Animate();
        }
    }
    SoundMgr::PlaySound(SE_SYS_LIFE_SUP_ITEM_STAMP, 0.0f);
    m_IsDecided = true;
}

// 0x002CEEA0 Out
void LifeSupportWindow::Trans_Out()
{
    m_List.m_Control.SetFlags(ButtonActionControl::DISABLED);
    if (g_Unknown954378 != 0) {
        m_List.m_InOut.SetInEnd();
        m_List.m_InOut.SetState(InOutAnimation::STATE_OUT);
        return;
    }
    if (IsInitiativeSelected()) {
        m_Explain.StartAnimation(InOutWindow::ANIM_OUT);
    }
    m_List.StartAnimation(InOutWindow::ANIM_OUT);
}

// 0x002CE554 Neutral
void LifeSupportWindow::State_Neutral()
{
    if (m_IsLocked) {
        return;
    }
    ButtonActionControl* control = &m_List.m_Control;
    control->Update();
    if (control->m_pCurrent != NULL) {
        m_List.m_Layout.Animate();
    }
    if (control->IsSelectOkDone()) {
        const s32 index = control->GetPressedIndex();
        const u32 previous = g_LifeSupportSetting.selected;
        if (previous < static_cast<u32>(m_List.GetButtonNum())) {
            m_List.m_Buttons[previous].m_IsActive = true;
        }
        control->UnselectActive();
        control->ButtonActionControl::Reset();
        if (static_cast<u32>(index) < static_cast<u32>(m_List.GetButtonNum())) {
            ShowChosen(m_List.m_Buttons[index]);
            m_List.m_Layout.Animate();
        }
        nw::lyt::Pane* cursor = m_List.m_pCursor;
        if (cursor->m_pParent != NULL) {
            cursor->m_pParent->RemoveChild(cursor);
        }
        m_List.m_ButtonPanes[index]->PrependChild(m_List.m_pCursor);
        m_List.m_Layout.Animate();
        m_Explain.SetInitiative(index);
        const bool isExplained = IsInitiativeSelected();
        g_LifeSupportSetting.selected = index;
        if (isExplained) {
            Change(&LifeSupportWindow::State_Neutral);
        } else {
            Change(&LifeSupportWindow::State_ExplainIn);
        }
        return;
    }
    if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
        m_IsDecided = true;
    }
    if (!m_IsRefreshRequested) {
        return;
    }
    m_List.SetupItems();
    m_Explain.SetInitiative(g_LifeSupportSetting.selected);
    m_IsRefreshRequested = false;
    if (HasNewStamp(m_List)) {
        Change(&LifeSupportWindow::State_StampDemo);
    }
}

// 0x002CEF50 ExplainOut
void LifeSupportWindow::Trans_ExplainOut()
{
    m_Explain.StartAnimation(InOutWindow::ANIM_OUT);
}

// 0x002CEA44 ExplainIn
void LifeSupportWindow::State_ExplainIn()
{
    if (!m_Explain.UpdateAnimation()) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && !player->playerFlags.initiativeIntroExplained) {
        SvPlayerInitiative* initiative = &player->initiative;
        const u32 id = initiative->GetInitiative(0);
        BsMenuPassport::s_pInstance->OpenIntroDialog(id == SvInitiative::FashionForward);
    }
    Change(&LifeSupportWindow::State_Neutral);
}

// 0x002CEFE8 ExplainWait
void LifeSupportWindow::Trans_ExplainWait()
{
    m_IsDecided = true;
}

// 0x002CEFF4 slot 0x24
// 0x00776744 (thunk)
void LifeSupportWindow::Draw()
{
    m_List.InOutWindow::Draw();
    m_Explain.InOutWindow::Draw();
}

// 0x002CEAC4 Stamp Demo
void LifeSupportWindow::State_StampDemo()
{
    bool isDone = true;
    if (HasNewStamp(m_List)) {
        ssys::ma::lyt::Animation* stamp = &m_List.m_StampAnim;
        if (stamp->IsDone()) {
            SvPlayer* player = SvGetCurrentPlayer();
            SvPlayerInitiative* initiative = &player->initiative;
            for (u32 i = 0; i < ContentList::ITEM_NUM; i++) {
                if (!m_List.m_IsNewStamp[i]) {
                    continue;
                }
                m_List.m_Layout.UnbindAnimation(stamp, m_List.m_StampGroups[i], false);
                if (player != NULL) {
                    initiative->SetStampShown(initiative->GetInitiative(i));
                    initiative->SetCensusCounted(initiative->GetInitiative(i));
                }
            }
        } else {
            stamp->IncreaseFrame();
            m_List.m_Layout.Animate();
            isDone = false;
        }
    }
    if (IsInitiativeSelected()) {
        LifeSupportExplainWindow* explain = &m_Explain;
        bool isExplainDone = true;
        if (explain->m_IsNewStamp) {
            if (explain->m_StampAnim.IsDone()) {
                explain->m_Layout.UnbindAnimation(&explain->m_StampAnim, explain->m_pStampGroup, false);
            } else {
                explain->m_StampAnim.IncreaseFrame();
                explain->m_Layout.Animate();
                isExplainDone = false;
            }
        }
        isDone &= isExplainDone;
    }
    if (!isDone) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        BsMenuPassport* passport = BsMenuPassport::s_pInstance;
        SvPlayerInitiative* initiative = &player->initiative;
        const u32 id = initiative->GetInitiative(0);
        SvPlayerFlags* flags = &player->playerFlags;
        if (initiative->IsCompleted(SvInitiative::CouponKickoff)) {
            if (!flags->couponKickoffExplained) {
                flags->initiativeIntroExplained = true;
                flags->stampExplained = true;
                passport->OpenKickoffDialog();
                m_IsRefreshRequested = true;
            }
        } else if (!flags->stampExplained) {
            passport->OpenStampDialog(id == SvInitiative::FashionForward);
            flags->initiativeIntroExplained = true;
            m_IsRefreshRequested = true;
        }
    }
    Change(&LifeSupportWindow::State_Neutral);
}

// 0x002CEF60 ExplainWait
void LifeSupportWindow::State_ExplainWait()
{
    const SvPlayerFlags* flags = &SvGetCurrentPlayer()->playerFlags;
    // tpcExplained, initiativesExplained
    if (!TestFlagBit(flags, 0x26, 6) && !TestFlagBit(flags, 0x32, 1)) {
        return;
    }
    if (HasNewStamp(m_List)) {
        Change(&LifeSupportWindow::State_StampDemo);
    } else {
        Change(&LifeSupportWindow::State_Neutral);
    }
}

// 0x002CF02C slot 0x14
// 0x00776780 (thunk)
void LifeSupportWindow::StartOut()
{
    Change(&LifeSupportWindow::State_Out);
}

// 0x002CF210 slot 0x28
// 0x00776834 (thunk)
bool LifeSupportWindow::Finalize()
{
    const bool isListDone = m_List.ContentList::Finalize();
    const bool isExplainDone = m_Explain.LifeSupportExplainWindow::Finalize();
    if (!(isExplainDone & isListDone)) {
        return false;
    }
    m_Reader.Clear();
    return true;
}

// 0x002CF300 (name after the RTTI)
LifeSupportWindow::LifeSupportWindow() : m_IsRefreshRequested(false)
{
}

// 0x002CF4AC slot 0x00
// 0x00776924 (deleting thunk)
// 0x002CF494 (deleting dtor)
// 0x002CF4A4 (thunk)
LifeSupportWindow::~LifeSupportWindow()
{
    // (only the members are destroyed)
}

// 0x002CF04C slot 0x1C
// 0x002CF044 (thunk)
bool LifeSupportWindow::Setup()
{
    bool isRead = true;
    if (!m_Reader.ReadArc("Layout/passWin/m_plife.arc")) {
        isRead = false;
    } else {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                        fonts->GetFont(font::GARDEN_RUBY));
    }
    if (!isRead) {
        return false;
    }
    InOutWindow::InitArg arg;
    arg.reader = &m_Reader;
    arg.name = g_LifeSupportSetting.listName;
    arg.cmdCacheSize = CMD_CACHE_SIZE;
    arg.isUpper = false;
    const bool isListDone = m_List.Initialize(arg);
    arg.isUpper = true;
    arg.reader = &m_Reader;
    arg.name = g_LifeSupportSetting.explainName;
    arg.cmdCacheSize = CMD_CACHE_SIZE;
    if (!(m_Explain.Initialize(arg) & isListDone)) {
        return false;
    }
    Start("LifeSupportWindow", s_StateInfos, 8);
    Change(&LifeSupportWindow::State_Idle);
    return true;
}

// 0x0071FEE0 (copy in the area of the inline functions; the original calls it)
// 0x00776C48 (thunk)
bool LifeSupportWindow::IsOutDone() const
{
    return !IsState(&LifeSupportWindow::State_Out);
}
