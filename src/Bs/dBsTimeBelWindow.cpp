#include "Bs/dBsTimeBelWindow.h"
#include "Player/dPlayerApi.h"
#include "Npc/dNpcTalkRecept.h"
#include "applet/dErrEulaMgr.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsTelop.h"
#include "Bs/dBsTimeBelWindowExtern.h"
#include "Bs/dBsTourMgr.h"
#include "demo/demo_Api.h"
#include "event/dEventBase.h"
#include "event/event_Extern.h"
#include "font/dMgr.h"
#include "g3d/g3d_System.h"
#include "netgame/netgame_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "Other/dMenuBase.h"
#include "Other/dPaneVisible.h"
#include "Other/dRegion.h"
#include "Other/dTimeBellHioNode.h"
#include "Other/dTourData.h"
#include "Other/dTourResult.h"
#include "script/dNumberFormat.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dStrWeekLabel.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

#include "nn/nstd/nstd_String.h"

// 0x00951718
BsTimeBelWindow::State BsTimeBelWindow::s_State = {
    MODE_NONE, MODE_NUM, false, false, false, false, false, false, false, false, false, MONEY_KIND_INVENTORY, NULL, {0, 0, 0},
    -1,
};
// 0x00951738
const wchar_t* BsTimeBelWindow::s_AmPm[2] = {L"AM", L"PM"};
// 0x00951740
const char* BsTimeBelWindow::s_KindPanes[KIND_NUM] = {
    NULL, "N_fis_bug_00", "N_fis_01", "N_bug_01", "N_weed_00", "N_bln_00", "N_tresr_00", "N_dive_00", "N_bel_00",
    "N_fsl_00", "N_kakurenbo_00",
};
// 0x0095176C
const char* BsTimeBelWindow::s_CountNames[KIND_NUM][3] = {
    {NULL, NULL, NULL},    {"bug_01", "fis_01", "dive_01"}, {"fis_00", NULL, NULL},   {"bug_00", NULL, NULL},
    {"weed_00", NULL, NULL}, {"bln_00", NULL, NULL},        {"tresr_00", NULL, NULL}, {"dive_00", NULL, NULL},
    {"bell_00", NULL, NULL}, {NULL, NULL, NULL},            {NULL, NULL, NULL},
};
// 0x009517F0
const char* BsTimeBelWindow::s_BellPanes[3] = {"P_Mrk_fish_01", "P_Mrk_btfly_01", "P_Mrk_dive_01"};

// 0x00998F88
char16 BsTimeBelWindow::s_NumberText[26];
namespace {
// 0x00998FB0
TimeBellHioNode s_TimeBellHioNode;
} // namespace
// 0x00998FBC
nn::fnd::DateTimeParameters BsTimeBelWindow::s_EndDate;
// 0x00998FC8
nn::fnd::DateTimeParameters BsTimeBelWindow::s_StartDate;
// 0x00998FD4
ssys::ma::LoadSplit BsTimeBelWindow::s_File;
// 0x009990C0
script::WordPtr BsTimeBelWindow::s_NumberWord(BsTimeBelWindow::s_NumberText, 19);

// 0x00857B70
const BsTimeBelWindow::Info BsTimeBelWindow::s_StateInfos[5] = {
    {"待機", &BsTimeBelWindow::Trans_Wait, &BsTimeBelWindow::State_Wait},
    {"In", &BsTimeBelWindow::Trans_ClockIn, &BsTimeBelWindow::State_ClockIn},
    {"Out", &BsTimeBelWindow::Trans_ClockOut, &BsTimeBelWindow::State_ClockOut},
    {"In", &BsTimeBelWindow::Trans_TimerIn, &BsTimeBelWindow::State_TimerIn},
    {"Out", &BsTimeBelWindow::Trans_TimerOut, &BsTimeBelWindow::State_TimerOut},
};

// 0x00857C84
const BsTimeBelWindow::MoneyProc::Info BsTimeBelWindow::MoneyProc::s_StateInfos[4] = {
    {"待機", &BsTimeBelWindow::MoneyProc::Trans_Wait, &BsTimeBelWindow::MoneyProc::State_Wait},
    {"INアニメ", &BsTimeBelWindow::MoneyProc::Trans_In, &BsTimeBelWindow::MoneyProc::State_In},
    {"カウント", &BsTimeBelWindow::MoneyProc::Trans_Count, &BsTimeBelWindow::MoneyProc::State_Count},
    {"OUTアニメ", &BsTimeBelWindow::MoneyProc::Trans_Out, &BsTimeBelWindow::MoneyProc::State_Out},
};

namespace {
// a guest that is not applying a change of the host only sends requests
DECOMP_ALWAYS_INLINE bool IsRemote()
{
    return !BsTimeBelWindow::s_State.isReceiving && netgame::IsMultiPlayer() && !netgame::IsHost();
}

// the host sends the mode of the packet
DECOMP_ALWAYS_INLINE void SendMode(u32 mode)
{
    BsTimeBelWindow::Packet packet;
    packet.Load(netgame::GetState(BsTimeBelWindow::STATE_ID));
    packet.SetMode(mode);
    netgame::UpdateState(BsTimeBelWindow::STATE_ID, &packet, true);
}

DECOMP_ALWAYS_INLINE void StopInline()
{
    BsTimeBelWindow::State& state = BsTimeBelWindow::s_State;
    if (netgame::IsMultiPlayer()) {
        if (netgame::IsHost()) {
            state.nextMode = BsTimeBelWindow::MODE_NONE;
            state.mode = BsTimeBelWindow::MODE_NONE;
            state.isEnded = true;
            BsTimeBelWindow::Packet packet;
            packet.Load(netgame::GetState(BsTimeBelWindow::STATE_ID));
            packet.Clear();
            netgame::UpdateState(BsTimeBelWindow::STATE_ID, &packet, true);
        }
    } else {
        state.nextMode = BsTimeBelWindow::MODE_NONE;
        state.mode = BsTimeBelWindow::MODE_NONE;
        state.isEnded = true;
    }
}

DECOMP_ALWAYS_INLINE void CancelInline()
{
    if (!IsRemote()) {
        BsTimeBelWindow::s_State.nextMode = BsTimeBelWindow::MODE_NONE;
    }
}

DECOMP_ALWAYS_INLINE void StartTourInline(s8 minutes)
{
    BsTimeBelWindow::State& state = BsTimeBelWindow::s_State;
    if (IsRemote()) {
        return;
    }
    if (state.mode != BsTimeBelWindow::MODE_NONE && state.mode != BsTimeBelWindow::MODE_TIMER) {
        return;
    }
    state.nextMode = BsTimeBelWindow::MODE_TOUR;
    state.counts[0] = 0;
    state.counts[1] = 0;
    if (!state.isReceiving) {
        BsTimeBelWindow::s_EndDate = *time::GetCurrentDate();
        time::AddMinutes(&BsTimeBelWindow::s_EndDate, minutes);
    }
    BsTimeBelWindow::s_StartDate = BsTimeBelWindow::s_EndDate;
    time::SetMinute(&BsTimeBelWindow::s_StartDate, minutes);
}

DECOMP_ALWAYS_INLINE void FinishTourInline()
{
    if (IsRemote()) {
        return;
    }
    audio::bgm::GetFieldMusic()->StopIslandGame();
    if (netgame::IsMultiPlayer() && netgame::IsHost()) {
        SendMode(BsTimeBelWindow::Packet::PACKET_MODE_STOPPED);
    }
    BsTimeBelWindow::s_State.isEnded = true;
}

// the counts of the timer go into the chat log of BsBalloonChat
DECOMP_ALWAYS_INLINE void ShowTimerResult()
{
    if (BsBalloonChat::s_pInstance == NULL) {
        return;
    }
    script::WordFix<65> text;
    script::WordNumDigit number;
    script::UiMgr::s_pInstance->Begin(NULL);
    number.Func312CD4(BsTimeBelWindow::s_State.counts[0], 2, 6, 3);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 0);
    number.Func312CD4(BsTimeBelWindow::s_State.counts[2], 2, 6, 3);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 1);
    number.Func312CD4(BsTimeBelWindow::s_State.counts[1], 2, 6, 3);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 2);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_TIMER_RESULT, 0);
    script::UiMgr::s_pInstance->End();
    BsBalloonChat::s_pInstance->ShowTimer(&text);
}

// the money of a kind of the player (the frame of the color animation in frame)
DECOMP_ALWAYS_INLINE s32 GetMoneyOfKind(SvPlayer* player, u8 kind, s32 value)
{
    switch (kind) {
    case BsTimeBelWindow::MONEY_KIND_POCKET:
        return player->pocketMoney.Get();
    case BsTimeBelWindow::MONEY_KIND_INVENTORY:
        return GetBellsInPockets(&player->inventory);
    case BsTimeBelWindow::MONEY_KIND_MEDALS:
        return player->medalAmount.Get();
    case BsTimeBelWindow::MONEY_KIND_GAME_COINS:
        return Func6C9D58();
    case BsTimeBelWindow::MONEY_KIND_MEOW_COUPONS:
        return player->meowCouponData.meowCoupons.Get();
    }
    return value;
}
} // namespace

// 0x001AD8A8 (name is ours)
void BsTimeBelWindow::MoneyCounter::Setup(::Layout* layout, const ssys::ma::lyt::ResAccInterface* resAcc)
{
    m_pLayout = layout;
    g_FormatBuffer.format("%s_%s.bclan", "time_bel_win", "in");
    m_AnimIn.Initialize(g_FormatBuffer.getCString(), resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "time_bel_win", "out");
    m_AnimOut.Initialize(g_FormatBuffer.getCString(), resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "time_bel_win", "clr_mdl");
    m_AnimColor.Initialize(g_FormatBuffer.getCString(), resAcc);
    m_pTextBox = m_pLayout->FindTextBox("T_bell_00");
    m_pGroup = m_pLayout->FindGroup("G_bell_00");
    m_IsIn = false;
    m_IsOut = false;
}

// 0x001AD9A0 (name is ours)
void BsTimeBelWindow::MoneyCounter::Draw()
{
    script::NumberFormat format;
    const s32 value = m_Value > 9999999 ? 9999999 : m_Value;
    if (m_Kind == MONEY_KIND_POCKET || m_Kind == MONEY_KIND_INVENTORY) {
        format.Format(&m_Word, value, 10);
    } else {
        format.Format(&m_Word, value, 10, script::NumberFormat::PAD_BY_REGION, script::NumberFormat::SEPARATOR_BY_REGION);
    }
    m_pTextBox->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
    m_pLayout->m_IsAnimationChanged = true;
}

// 0x001ADA4C (name is ours)
void BsTimeBelWindow::MoneyCounter::SetKind(u8 kind)
{
    if (m_Kind == kind) {
        return;
    }
    m_Kind = kind;
    f32 frame = 0.0f;
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player == NULL) {
        m_Value = 0;
    } else {
        switch (kind) {
        case MONEY_KIND_POCKET:
            m_Value = player->pocketMoney.Get();
            break;
        case MONEY_KIND_INVENTORY:
            m_Value = GetBellsInPockets(&player->inventory);
            break;
        case MONEY_KIND_MEDALS:
            m_Value = player->medalAmount.Get();
            frame = 1.0f;
            break;
        case MONEY_KIND_GAME_COINS:
            m_Value = Func6C9D58();
            frame = 2.0f;
            break;
        case MONEY_KIND_MEOW_COUPONS:
            m_Value = player->meowCouponData.meowCoupons.Get();
            frame = 3.0f;
            break;
        }
    }
    m_pLayout->BindAnimation(&m_AnimColor);
    m_AnimColor.SetFrame(frame);
    m_pLayout->Animate();
    m_pLayout->UnbindAnimation(&m_AnimColor);
    Draw();
}

// 0x001CE324 (name is ours)
void BsTimeBelWindow::Packet::SetCount(s32 count)
{
    const u32 player = netgame::GetMyPlayerNo();
    if (player != 0) {
        m_Word = (m_Word & ~(0x7F << (player * 8 - 8))) | ((count & 0x7F) << (player * 8 - 8));
    } else {
        m_Half = (m_Half & 0x8000) | (count & ~0x8000);
    }
}

// 0x001CE380 (name is ours)
void BsTimeBelWindow::Packet::SetRequest(u32 request)
{
    m_Bytes[0] = (m_Bytes[0] & ~0x30) | ((request & 3) << 4);
}

// 0x001CE398 (name is ours)
void BsTimeBelWindow::Packet::ClearRequest()
{
    m_Bytes[0] &= ~0x30;
}

// 0x001CE3A8 (name is ours)
void BsTimeBelWindow::Packet::SetMode(u32 mode)
{
    m_Word = (m_Word & ~0xC0000000) | (mode << 30);
}

// 0x001CE3BC (name is ours)
void BsTimeBelWindow::Packet::ClearCounts()
{
    m_Word &= 0xFF000000;
    m_Half &= ~0xFF;
}

// 0x001CE3D8 (name is ours)
void BsTimeBelWindow::Packet::ClearMode()
{
    m_Word &= ~0xC0000000;
}

// 0x001CE3E8 (name is ours)
void BsTimeBelWindow::Packet::SetFlag(bool flag)
{
    m_Half = (m_Half & ~0x8000) | (flag ? 0x8000 : 0);
}

// 0x001CE408 (name is ours)
void BsTimeBelWindow::Packet::SetPlayers()
{
    m_Word &= ~0x3C000000;
    for (u32 i = 1; i < 4; i++) {
        if (netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(i))) {
            m_Word |= 1 << (i + 26);
        }
    }
}

// 0x001CE458 (name is ours)
void BsTimeBelWindow::Packet::ClearPlayers()
{
    m_Word &= ~0x3C000000;
}

// 0x001CE468 (name is ours)
void BsTimeBelWindow::Packet::ClearMissingPlayers()
{
    if ((m_Word >> 30) == 0) {
        return;
    }
    u32 mask = ~0x3C000000;
    for (u32 i = 1; i < 4; i++) {
        if (netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(i))) {
            mask |= 1 << (i + 26);
        }
    }
    m_Word &= mask;
}

// 0x001CE4C0 (name is ours)
void BsTimeBelWindow::Packet::Load(const void* state)
{
    if (state != NULL) {
        nnnstdMemCpy(this, state, sizeof(Packet));
    }
}

// 0x001CE4D4 (name is ours)
void BsTimeBelWindow::Packet::Clear()
{
    m_Word &= ~0xC0000000;
    m_Word &= ~0x07800000;
}

// 0x001CE4E8 (name is ours)
void BsTimeBelWindow::Packet::SetCommand(u32 command)
{
    m_Word = (m_Word & ~0x07800000) | ((command & 0xF) << 23);
}

// 0x001CE500 (name is ours)
s32 BsTimeBelWindow::Packet::GetCount(u32 player) const
{
    if (player != 0) {
        const u32 count = (m_Word >> (player * 8 - 8)) & 0x7F;
        return count > 99 ? 99 : count;
    }
    const u32 count = m_Half & ~0xC000;
    return count > 9999 ? 9999 : count;
}

// 0x001CE544 (name is ours)
void BsTimeBelWindow::Packet::ClearCommand()
{
    m_Word &= ~0x07800000;
}

// 0x001CE554 (name is ours)
void BsTimeBelWindow::Packet::SetMinutes(u32 minutes)
{
    m_Bytes[0] = (minutes & 0xF) | (m_Bytes[0] & 0xF0);
}

// 0x0070F000 (name is ours)
bool BsTimeBelWindow::Packet::IsForMe() const
{
    if (netgame::GetMyPlayerNo() == 0) {
        return true;
    }
    return (m_Word & (1 << (netgame::GetMyPlayerNo() + 26))) != 0;
}

// 0x002904BC (name is ours)
void BsTimeBelWindow::Stop()
{
    StopInline();
}

// 0x00290544 (name is ours)
void BsTimeBelWindow::StartTimer(u32 minutes)
{
    State& state = s_State;
    switch (state.mode) {
    case MODE_NONE:
        break;
    case MODE_WEED:
        if (state.counts[0] != 0) {
            return;
        }
        break;
    case MODE_TIMER:
        if (!state.isEnded) {
            return;
        }
        break;
    default:
        return;
    }
    if (IsRemote()) {
        Packet packet;
        packet.Load(netgame::GetState(STATE_ID));
        if (minutes < 16) {
            packet.SetRequest(Packet::REQUEST_START_TIMER);
            packet.SetMinutes(static_cast<s8>(minutes));
            netgame::UpdateState(STATE_ID, &packet, true);
        }
        return;
    }
    state.nextMode = MODE_TIMER;
    if (!state.isReceiving) {
        s_EndDate = *time::GetCurrentDate();
        time::AddMinutes(&s_EndDate, minutes);
    }
    s_StartDate = s_EndDate;
    time::SetMinute(&s_StartDate, static_cast<s8>(minutes));
}

// 0x00290690 (name is ours)
void BsTimeBelWindow::ResetUnlessSaving()
{
    State& state = s_State;
    if (state.isSaving) {
        state.isSaving = false;
    } else if (state.mode == MODE_WEED || state.mode == MODE_HIDE_AND_SEEK) {
        state.nextMode = MODE_NONE;
        state.mode = MODE_NONE;
    }
}

// 0x002906C4 (name is ours)
void BsTimeBelWindow::AddCount2()
{
    State& state = s_State;
    if (state.mode == MODE_TIMER && !state.isEnded) {
        state.counts[2]++;
        if (state.counts[2] >= 1000) {
            state.counts[2] = 999;
        }
    }
}

// 0x00290700 (name is ours)
nw::lyt::Pane* BsTimeBelWindow::GetTimePane()
{
    BsTimeBelWindow* window = s_State.pWindow;
    return window != NULL ? window->m_pTimePane : NULL;
}

// 0x00290718 (name is ours)
void BsTimeBelWindow::SetTimeVisible(bool visible)
{
    if (s_State.pWindow != NULL) {
        SetFlagVisible(s_State.pWindow->m_pTimePane, visible);
        s_State.pWindow->m_ClockLayout.ssys::ma::lyt::Layout::Animate();
    }
}

// 0x00290750 (name is ours)
void BsTimeBelWindow::Number::Draw()
{
    script::NumberFormat format;
    format.Format(&s_NumberWord, m_Value, m_Digits, script::NumberFormat::PAD_ZERO_LEFT,
                  script::NumberFormat::SEPARATOR_BY_REGION);
    m_pTextBox->SetString(reinterpret_cast<const wchar_t*>(s_NumberText), 0);
}

// 0x002907B4 (name is ours)
void BsTimeBelWindow::Number::Setup(s32 value, nw::lyt::TextBox* textBox, bool isTour, s32 digits)
{
    m_Digits = digits;
    m_pTextBox = textBox;
    m_Step = 0;
    m_Frame = 0;
    m_IsTour = isTour;
    m_Value = value;
    m_Target = value;
    m_Draw = isTour ? &Number::DrawTour : &Number::Draw;
    m_FrameMax = 8;
    if (!stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        m_IsDone = true;
    } else if (TourResult::s_pInstance == NULL || TourResult::s_pInstance->m_FinishTime > 0 || TourData::s_pInstance == NULL) {
        m_IsDone = true;
    } else {
        m_IsDone = ::GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_TREASURE_HUNT;
    }
    if (m_pTextBox != NULL) {
        (this->*m_Draw)();
    }
}

// 0x002908B8 (name is ours)
bool BsTimeBelWindow::Number::Update()
{
    bool result = false;
    if (m_Frame < m_FrameMax) {
        m_Frame++;
    }
    if (m_pTextBox == NULL || m_Step == 0) {
        if (!m_IsDone && TourResult::s_pInstance->GetGrade() != TourResult::GRADE_NONE) {
            SoundMgr::PlaySound(SE_SYS_TOUR_NORMA_CLEAR);
            m_IsDone = true;
            return true;
        }
        return false;
    }
    const bool isChanged = m_Value != m_Target;
    if (ssys::ma::Chase(&m_Value, m_Target, m_Step)) {
        if (isChanged) {
            if (m_IsTour) {
                if (!m_IsDone && TourResult::s_pInstance->GetGrade() != TourResult::GRADE_NONE) {
                    result = true;
                    SoundMgr::PlaySound(SE_SYS_TOUR_NORMA_CLEAR);
                    m_IsDone = true;
                } else {
                    SoundMgr::PlaySound(SE_SYS_MONEY_ROLL_F);
                }
            } else if (m_Sound != 0 && m_Value != 0) {
                if (!m_IsDone && TourResult::s_pInstance->GetGrade() != TourResult::GRADE_NONE) {
                    result = true;
                    SoundMgr::PlaySound(SE_SYS_TOUR_NORMA_CLEAR);
                    m_IsDone = true;
                } else if (m_Sound == SE_SYS_TOUR_BALLOON_SCORE) {
                    SoundMgr::PlaySound(m_Step >= 3 ? SE_SYS_TOUR_BALLOON_SCORE_BONUS : SE_SYS_TOUR_BALLOON_SCORE);
                } else {
                    SoundMgr::PlaySound(static_cast<SeID>(m_Sound), GetPaneSoundPan(m_pTextBox));
                }
            }
        }
        m_Step = 0;
    } else if (m_IsTour) {
        SoundMgr::SSetHeldSoundPan(SE_SYS_MONEY_ROLL, 0.0f);
    }
    (this->*m_Draw)();
    return result;
}

// 0x00290AA8 (name is ours)
void BsTimeBelWindow::Number::DrawTour()
{
    script::NumberFormat format;
    if (GetRegion() == event::REGION_EUROPE_GERMAN) {
        format.Format(&s_NumberWord, m_Value, m_Digits, script::NumberFormat::PAD_ZERO_LEFT_SEPARATED,
                      script::NumberFormat::SEPARATOR_PERIOD);
    } else {
        format.Format(&s_NumberWord, m_Value, m_Digits, script::NumberFormat::PAD_ZERO_LEFT_SEPARATED,
                      script::NumberFormat::SEPARATOR_BY_REGION);
    }
    m_pTextBox->SetString(reinterpret_cast<const wchar_t*>(s_NumberText), 0);
}

// 0x00290B40 (name is ours)
void BsTimeBelWindow::FinishTour()
{
    FinishTourInline();
}

// 0x00290BF4 (name is ours)
void BsTimeBelWindow::UpdateClock()
{
    State& state = s_State;
    Packet packet;
    packet.Load(netgame::GetState(STATE_ID));
    if (state.mode == MODE_NONE) {
        if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
            m_Date = *time::GetRealDate();
        } else {
            m_Date = *time::GetCurrentDate();
        }
        return;
    }
    if (state.isEnded) {
        return;
    }
    if (state.mode == MODE_WEED) {
        if (m_Date.hour == 1 || state.counts[0] <= 0) {
            return;
        }
        m_Date = *time::GetCurrentDate();
        time::Func30A5AC(&m_Date, 0, -m_StartDate.hour, -m_StartDate.minute, -m_StartDate.second);
        if (m_StartDate.milliSecond > m_Date.milliSecond) {
            time::AddSeconds(&m_Date, -1);
        }
        state.seconds = m_Date.minute;
        const bool isEnded = Func2FB6DC(*time::GetCurrentDate(), m_EndDate);
        if (isEnded) {
            time::SetHour(&m_Date, 1);
            time::SetMinute(&m_Date, 0);
            time::SetSecond(&m_Date, 0);
            s_EndDate = m_Date;
            state.seconds = 60;
        } else if (m_Date.hour > 0) {
            time::SetMinute(&m_Date, 0);
            time::SetSecond(&m_Date, 0);
            state.seconds = 60;
        }
        if (netgame::IsMultiPlayer()) {
            if (netgame::IsHost()) {
                if (isEnded && packet.GetMode() != Packet::PACKET_MODE_ENDED) {
                    packet.SetMode(Packet::PACKET_MODE_ENDED);
                    netgame::UpdateState(STATE_ID, &packet, true);
                    SvPlayer* player = SvGetCurrentPlayer();
                    if (m_Date.hour != 0) {
                        player->specialMail.unk_0x3C = 60;
                        state.seconds = 60;
                    } else {
                        player->specialMail.unk_0x3C = m_Date.minute;
                        state.seconds = m_Date.minute;
                    }
                    SetColonVisible(true);
                }
            } else if (packet.GetMode() == Packet::PACKET_MODE_ENDED && !isEnded) {
                time::SetHour(&m_Date, 1);
                time::SetMinute(&m_Date, 0);
                time::SetSecond(&m_Date, 0);
                s_EndDate = m_Date;
                state.seconds = 60;
                SetColonVisible(true);
            }
        } else if (isEnded) {
            SetColonVisible(true);
            SvPlayer* player = SvGetCurrentPlayer();
            if (m_Date.hour != 0) {
                player->specialMail.unk_0x3C = 60;
                state.seconds = 60;
            } else {
                player->specialMail.unk_0x3C = m_Date.minute;
                state.seconds = m_Date.minute;
            }
        }
    } else {
        m_Date = m_EndDate;
        const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
        time::Func30A5AC(&m_Date, 0, -now->hour, -now->minute, 1 - now->second);
        if (now->milliSecond > m_Date.milliSecond) {
            time::AddSeconds(&m_Date, -1);
        }
        state.isEnded = Func2FB6DC(*now, m_EndDate);
        if (state.isEnded) {
            time::SetMinute(&m_Date, 0);
            time::SetSecond(&m_Date, 0);
        }
        const BsTelop::TelopName telop = state.mode == MODE_HIDE_AND_SEEK ? BsTelop::TELOP_HIDE_AND_SEEK_TIME_UP
                                                                          : BsTelop::TELOP_TIMER_TIME_UP;
        bool isTelop = false;
        if (netgame::IsMultiPlayer()) {
            if (netgame::IsHost()) {
                if (state.isEnded && packet.GetMode() != Packet::PACKET_MODE_ENDED) {
                    packet.SetMode(Packet::PACKET_MODE_ENDED);
                    netgame::UpdateState(STATE_ID, &packet, true);
                    isTelop = true;
                }
            } else if (packet.GetMode() != Packet::PACKET_MODE_ENDED) {
                if (state.isEnded) {
                    state.isEnded = false;
                }
            } else {
                if (!state.isEnded) {
                    time::SetMinute(&m_Date, 0);
                    time::SetSecond(&m_Date, 0);
                    state.isEnded = true;
                }
                isTelop = true;
            }
        } else if (state.isEnded) {
            isTelop = true;
        }
        if (isTelop && state.mode != MODE_TOUR) {
            if (state.mode == MODE_HIDE_AND_SEEK) {
                audio::bgm::GetStageOpusMgr()->ResetHide();
            }
            BsTelop::ShowTelop(telop);
        }
        state.seconds = m_Date.minute * 60 + m_Date.second;
    }
    if (!state.isEnded || state.mode == MODE_TOUR) {
        return;
    }
    SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
    if (state.mode != MODE_TIMER) {
        return;
    }
    ShowTimerResult();
}

// 0x002912B8 (name is ours)
bool BsTimeBelWindow::ShowMoney(u8 kind)
{
    State& state = s_State;
    if (state.isMoneyShown) {
        return false;
    }
    state.isMoneyShown = true;
    state.moneyKind = kind;
    return true;
}

// 0x002912E4 (name is ours)
void BsTimeBelWindow::UpdateCounters()
{
    State& state = s_State;
    const bool isWait = state.isShown && state::Mode<BsTimeBelWindow>::GetState() == &BsTimeBelWindow::State_Wait;
    if (state.mode == MODE_TOUR) {
        s32 score = TourResult::s_pInstance->GetMyScore();
        if (score > m_Max) {
            score = m_Max;
        }
        s32 total;
        if (m_Kind == KIND_BALLOON) {
            total = TourResult::s_pInstance->GetTotalScore();
            if (total > m_Max) {
                total = m_Max;
            }
        } else if (m_Kind == KIND_TREASURE) {
            total = TourData::s_pInstance->m_TreasurePairNum - TourResult::s_pInstance->GetTotalScore();
            if (total > m_Max) {
                total = m_Max;
            }
            score = TourData::s_pInstance->m_TreasurePairNum - TourResult::s_pInstance->GetMyScore();
            if (score > m_Max) {
                score = m_Max;
            }
        } else {
            total = TourResult::s_pInstance->GetTotalScore();
            if (total > m_Max) {
                total = m_Max;
            }
        }
        if (m_Kind == KIND_FOSSIL) {
            const s32 rest = m_TreasureNum - total;
            for (u32 i = 0; i < m_TreasureNum; i++) {
                if (!isWait) {
                    // (the original resets the frame of the hide-and-seek marks here)
                    m_HideMarks[i].m_Frame = 0;
                }
                const bool isShown = state.isShown;
                Mark& mark = m_Marks[i];
                if (!mark.m_IsActive) {
                    if (mark.m_Frame >= 8) {
                        mark.m_SavedScore = score;
                    }
                    mark.m_IsActive = score - mark.m_SavedScore + rest < mark.m_No;
                    if (mark.m_IsActive) {
                        if (mark.m_Sound != 0) {
                            SoundMgr::PlaySound(static_cast<SeID>(mark.m_Sound), GetPaneSoundPan(mark.m_pPane));
                        }
                        if (!isShown) {
                            mark.m_Anim.SetLastFrame();
                            mark.m_pLayout->m_IsAnimationChanged = true;
                        }
                    }
                }
                if (mark.m_Frame < 8) {
                    mark.m_Frame++;
                }
                if (mark.m_IsActive && !mark.m_Anim.IsDone()) {
                    mark.m_Anim.IncreaseFrame();
                    mark.m_pLayout->m_IsAnimationChanged = true;
                }
            }
            return;
        }
        if (m_Kind == KIND_HIDE_AND_SEEK) {
            const s32 rest = m_TreasureNum - total;
            for (u32 i = 0; i < m_TreasureNum; i++) {
                if (!isWait) {
                    m_HideMarks[i].m_Frame = 0;
                }
                const bool isShown = state.isShown;
                Mark& mark = m_HideMarks[i];
                if (!mark.m_IsActive) {
                    if (mark.m_Frame >= 8) {
                        mark.m_SavedScore = score;
                    }
                    mark.m_IsActive = score - mark.m_SavedScore + rest < mark.m_No;
                    if (mark.m_IsActive) {
                        if (mark.m_Sound != 0) {
                            SoundMgr::PlaySound(static_cast<SeID>(mark.m_Sound), GetPaneSoundPan(mark.m_pPane));
                        }
                        if (!isShown) {
                            mark.m_Anim.SetLastFrame();
                            mark.m_pLayout->m_IsAnimationChanged = true;
                        }
                    }
                }
                if (mark.m_Frame < 8) {
                    mark.m_Frame++;
                }
                if (mark.m_IsActive && !mark.m_Anim.IsDone()) {
                    mark.m_Anim.IncreaseFrame();
                    mark.m_pLayout->m_IsAnimationChanged = true;
                }
            }
            return;
        }
        if (m_pCountA == NULL) {
            return;
        }
        if (!isWait) {
            m_NumberA.m_Frame = 0;
        }
        Number& number = m_NumberA;
        if (number.m_Value != total && number.m_Step == 0) {
            if (number.m_FrameMax <= number.m_Frame) {
                number.m_SavedScore = score;
            }
            const s32 target = total - (score - number.m_SavedScore);
            number.m_Target = target;
            if (target != number.m_Value) {
                if (!state.isShown) {
                    number.m_Value = target;
                } else if (number.m_IsTour) {
                    s32 step = static_cast<u32>(target - number.m_Value) / 15;
                    number.m_Step = step;
                    if (step % 5 == 0) {
                        number.m_Step = step + 1;
                    }
                } else {
                    number.m_Step = target - number.m_Value;
                }
            }
        }
        if (number.Update()) {
            m_TimerLayout.BindAnimation(&m_TimerSwitch);
            m_TimerSwitch.SetFrame(0.0f);
        }
        m_TimerLayout.m_IsAnimationChanged = true;
        return;
    }
    if (state.mode == MODE_NONE || state.mode == MODE_HIDE_AND_SEEK) {
        return;
    }
    Packet packet;
    packet.Load(netgame::GetState(STATE_ID));
    if (state.mode == MODE_WEED && state.counts[0] > 0 && !state.isEnded) {
        if (netgame::IsMultiPlayer()) {
            if (netgame::IsHost()) {
                if (!IsSaveIoOnWholeFile() && ++m_SyncCounter > 10) {
                    state.counts[0] = Func114B08();
                    if (state.mode != MODE_WEED || state.counts[0] == 0) {
                        s_EndDate = m_Date;
                        BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_STOP);
                        SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
                        SetColonVisible(true);
                        SvPlayer* player = SvGetCurrentPlayer();
                        if (m_Date.hour != 0) {
                            player->specialMail.unk_0x3C = 60;
                            state.seconds = 60;
                        } else {
                            player->specialMail.unk_0x3C = m_Date.minute;
                            state.seconds = m_Date.minute;
                        }
                    }
                    if (packet.GetCount(0) != state.counts[0]) {
                        packet.SetCount(state.mode == MODE_WEED ? state.counts[0] : 0);
                        if (state.mode != MODE_WEED || state.counts[0] == 0) {
                            time::SvTimeSet(reinterpret_cast<SvTime*>(packet.m_Time), m_Date);
                        }
                        netgame::UpdateState(STATE_ID, &packet, true);
                    }
                    m_SyncCounter = 0;
                }
            } else {
                state.counts[0] = packet.GetCount(0);
                if (state.mode != MODE_WEED || state.counts[0] == 0) {
                    BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_STOP);
                    SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
                    SetColonVisible(true);
                    m_Date = time::SvTimeToParameters(reinterpret_cast<const SvTime*>(packet.m_Time));
                    s_EndDate = m_Date;
                }
            }
        } else if (!IsSaveIoOnWholeFile() && ++m_SyncCounter > 10) {
            state.counts[0] = Func114B08();
            if (state.mode != MODE_WEED || state.counts[0] == 0) {
                s_EndDate = m_Date;
                BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_STOP);
                SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
                SetColonVisible(true);
                SvPlayer* player = SvGetCurrentPlayer();
                if (m_Date.hour != 0) {
                    player->specialMail.unk_0x3C = 60;
                    state.seconds = 60;
                } else {
                    player->specialMail.unk_0x3C = m_Date.minute;
                    state.seconds = m_Date.minute;
                }
            }
        }
    } else if (state.mode != MODE_WEED && state.isEnded) {
        return;
    }
    if (!isWait) {
        m_NumberA.m_Frame = 0;
        m_NumberC.m_Frame = 0;
        m_NumberB.m_Frame = 0;
    }
    if (m_pCountA != NULL) {
        if (m_NumberA.m_Target != state.counts[0] && m_NumberA.m_FrameMax <= m_NumberA.m_Frame) {
            m_NumberA.m_Target = state.counts[0];
            m_NumberA.m_Step = state.counts[0] - m_NumberA.m_Value;
        }
        m_NumberA.Update();
        m_TimerLayout.m_IsAnimationChanged = true;
    }
    if (m_pCountB != NULL) {
        if (m_NumberB.m_Target != state.counts[1] && m_NumberB.m_FrameMax <= m_NumberB.m_Frame) {
            m_NumberB.m_Target = state.counts[1];
            m_NumberB.m_Step = state.counts[1] - m_NumberB.m_Value;
        }
        m_NumberB.Update();
        m_TimerLayout.m_IsAnimationChanged = true;
    }
    if (m_pCountC != NULL) {
        if (m_NumberC.m_Target != state.counts[2] && m_NumberC.m_FrameMax <= m_NumberC.m_Frame) {
            m_NumberC.m_Target = state.counts[2];
            m_NumberC.m_Step = state.counts[2] - m_NumberC.m_Value;
        }
        m_NumberC.Update();
        m_TimerLayout.m_IsAnimationChanged = true;
    }
}

// 0x00291B6C (name is ours)
void BsTimeBelWindow::AddCount0()
{
    State& state = s_State;
    if (state.mode == MODE_TIMER && !state.isEnded) {
        state.counts[0]++;
        if (state.counts[0] >= 1000) {
            state.counts[0] = 999;
        }
    }
}

// 0x00291BA8 (name is ours)
s32 BsTimeBelWindow::GetWeedMinutes()
{
    return s_State.mode == MODE_WEED ? s_State.seconds : 60;
}

// 0x00291BC4 (name is ours)
void BsTimeBelWindow::State_Wait()
{
    State& state = s_State;
    if (!Func566AD0()) {
        return;
    }
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        state.isShown = true;
        return;
    }
    if (state.mode != MODE_NONE) {
        if (state.isEnded && state.mode != MODE_TOUR) {
            if (++m_WaitCounter > 150) {
                state.nextMode = MODE_NONE;
                return;
            }
        }
        if (state.isShown) {
            if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) && state.mode != MODE_TOUR) {
                Change(&BsTimeBelWindow::State_TimerOut);
                return;
            }
            for (u32 i = 0; i < 5; i++) {
                if (BsMenuMgr::IsMenuOpen(s_MenuKinds[i])) {
                    Change(&BsTimeBelWindow::State_TimerOut);
                    return;
                }
            }
            return;
        }
        if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
            return;
        }
        for (u32 i = 0; i < 5; i++) {
            if (BsMenuMgr::IsMenuOpen(s_MenuKinds[i])) {
                return;
            }
        }
        Change(&BsTimeBelWindow::State_TimerIn);
        return;
    }
    const u32 input = BsMenuMgr::INPUT_A | BsMenuMgr::INPUT_B | BsMenuMgr::INPUT_X | BsMenuMgr::INPUT_Y |
                      BsMenuMgr::INPUT_START | BsMenuMgr::INPUT_DPAD_UP | BsMenuMgr::INPUT_DPAD_DOWN |
                      BsMenuMgr::INPUT_DPAD_LEFT | BsMenuMgr::INPUT_DPAD_RIGHT | BsMenuMgr::INPUT_CPAD_UP |
                      BsMenuMgr::INPUT_CPAD_DOWN | BsMenuMgr::INPUT_CPAD_LEFT | BsMenuMgr::INPUT_CPAD_RIGHT;
    if (BsMenuMgr::s_pInstance->IsHold(input)) {
        m_WaitCounter = 0;
    } else if (m_WaitCounter <= 45) {
        m_WaitCounter++;
    }
    if (stage::GetCurrent() == stage::NAME_TOUR_DESK || stage::GetCurrent() == stage::NAME_LOBBY_ISLAND ||
        demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) || netgame::GetNetgameType() == netgame::TYPE_DREAM ||
        !PlayerIsFishing()) {
        if (state.isShown) {
            Change(&BsTimeBelWindow::State_ClockOut);
        }
        return;
    }
    if (m_WaitCounter > 45) {
        if (!state.isShown) {
            Change(&BsTimeBelWindow::State_ClockIn);
        }
        return;
    }
    if (BsMenuMgr::s_pInstance->IsHold(input) && state.isShown) {
        Change(&BsTimeBelWindow::State_ClockOut);
    }
}

// 0x00291E24 (name is ours)
void BsTimeBelWindow::Trans_Wait()
{
    m_WaitCounter = 0;
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        m_ClockLayout.BindAnimation(&m_ClockIn, m_pClockGroup, false);
        m_ClockIn.SetLastFrame();
        m_ClockLayout.ssys::ma::lyt::Layout::Animate();
        m_ClockLayout.UnbindAnimation(&m_ClockIn, m_pClockGroup, false);
    }
}

// 0x00291E8C (name is ours)
void BsTimeBelWindow::DrawClock()
{
    if (!m_IsAmPmHidden) {
        const bool isAm = m_Date.hour < 12;
        if (m_IsAm != isAm) {
            m_pAmPm->SetString(s_AmPm[!isAm], 0);
            m_pAmPmShadow->SetString(s_AmPm[!isAm], 0);
            m_IsAm = isAm;
        }
    }
    (this->*m_DrawHour)();
    DrawNumber(m_Date.minute, script::NumberFormat::PAD_ZERO_LEFT, m_pMinutes, m_pMinutesShadow);
}

// 0x00291F4C (name is ours)
void BsTimeBelWindow::DrawTimer()
{
    DrawNumber(m_Date.second, script::NumberFormat::PAD_ZERO_LEFT, m_pSeconds, m_pSecondsShadow);
    if (s_State.mode == MODE_WEED && m_Date.hour > 0) {
        DrawNumber(60, script::NumberFormat::PAD_ZERO_LEFT, m_pMinutes, m_pMinutesShadow);
        return;
    }
    DrawNumber(m_Date.minute, script::NumberFormat::PAD_ZERO_LEFT, m_pMinutes, m_pMinutesShadow);
}

// 0x00291FD4 (name is ours)
void BsTimeBelWindow::DrawNumber(s32 value, u8 padMode, nw::lyt::TextBox* textBox, nw::lyt::TextBox* shadow)
{
    script::NumberFormat format;
    format.Format(&m_Word, value, 2, padMode, script::NumberFormat::SEPARATOR_BY_REGION);
    textBox->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
    if (shadow != NULL) {
        shadow->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
    }
}

// 0x00292060 (name is ours)
void BsTimeBelWindow::DrawHour24()
{
    DrawNumber(m_Date.hour, script::NumberFormat::PAD_SPACE_LEFT, m_pHour, m_pHourShadow);
}

// 0x00292088 (name is ours)
void BsTimeBelWindow::DrawHour12()
{
    s32 hour = m_Date.hour;
    if (hour > 12) {
        hour -= 12;
    } else if (hour == 0) {
        hour = 12;
    }
    DrawNumber(hour, script::NumberFormat::PAD_SPACE_LEFT, m_pHour, m_pHourShadow);
}

// 0x002920C4 (name is ours)
void BsTimeBelWindow::UpdateNet()
{
    State& state = s_State;
    Packet packet;
    packet.Load(netgame::GetState(STATE_ID));
    if (netgame::IsHost()) {
        const u32 request = packet.GetRequest();
        if (request != Packet::REQUEST_NONE) {
            if (request == Packet::REQUEST_STOP_TIMER) {
                StopTimer();
                packet.SetMode(Packet::PACKET_MODE_STOPPED);
            } else {
                StartTimer(packet.GetMinutes());
            }
            packet.ClearRequest();
        } else {
            switch (state.mode) {
            case MODE_NONE:
                if (packet.GetCommand() == Packet::COMMAND_NONE && packet.GetMode() == Packet::PACKET_MODE_NONE) {
                    return;
                }
                packet.Clear();
                break;
            case MODE_TIMER:
                if (state.isEnded) {
                    return;
                }
                if (packet.GetCommand() == Packet::COMMAND_TIMER && packet.GetMode() == Packet::PACKET_MODE_STARTED) {
                    return;
                }
                packet.ClearPlayers();
                time::SvTimeSet(reinterpret_cast<SvTime*>(packet.m_Time), m_EndDate);
                packet.SetMinutes(m_StartDate.minute);
                packet.SetMode(Packet::PACKET_MODE_STARTED);
                packet.SetCommand(Packet::COMMAND_TIMER);
                break;
            case MODE_WEED:
                if (state.isEnded && state.counts[0] <= 0) {
                    return;
                }
                if (packet.GetCommand() == Packet::COMMAND_WEED && packet.GetMode() == Packet::PACKET_MODE_STARTED) {
                    return;
                }
                packet.ClearPlayers();
                time::SvTimeSet(reinterpret_cast<SvTime*>(packet.m_Time), m_EndDate);
                packet.SetCount(state.mode == MODE_WEED ? state.counts[0] : 0);
                packet.SetMode(Packet::PACKET_MODE_STARTED);
                packet.SetCommand(Packet::COMMAND_WEED);
                break;
            default:
                return;
            }
        }
        netgame::UpdateState(STATE_ID, &packet, true);
        return;
    }
    state.isReceiving = true;
    const u32 command = packet.GetCommand();
    const u32 mode = packet.GetMode();
    switch (state.mode) {
    case MODE_NONE:
        if (command == Packet::COMMAND_NONE || packet.GetMode() != Packet::PACKET_MODE_STARTED) {
            break;
        }
        s_EndDate = time::SvTimeToParameters(reinterpret_cast<const SvTime*>(packet.m_Time));
        if (command == Packet::COMMAND_TIMER) {
            if (mode == Packet::PACKET_MODE_STARTED) {
                StartTimer(packet.GetMinutes());
            }
        } else if (command == Packet::COMMAND_WEED) {
            StartWeeding();
            state.counts[0] = packet.GetCount(0);
            if (packet.IsForMe()) {
                if (state.counts[0] != 0) {
                    BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_START);
                } else {
                    BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_STOP);
                    SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
                }
            }
        } else {
            StartTourInline(packet.GetMinutes());
        }
        state.isCountdown = packet.IsForMe();
        break;
    case MODE_TIMER:
        if (state.isEnded) {
            if (command == Packet::COMMAND_TIMER && mode == Packet::PACKET_MODE_STARTED) {
                StartTimer(packet.GetMinutes());
                s_EndDate = time::SvTimeToParameters(reinterpret_cast<const SvTime*>(packet.m_Time));
                state.isCountdown = packet.IsForMe();
            }
            break;
        }
        if (command == Packet::COMMAND_TIMER && mode != Packet::PACKET_MODE_NONE) {
            if (mode == Packet::PACKET_MODE_ENDED) {
                break;
            }
            if (mode == Packet::PACKET_MODE_STOPPED) {
                StopTimer();
            }
            break;
        }
        CancelInline();
        break;
    case MODE_WEED:
        if (command == Packet::COMMAND_TIMER) {
            s_EndDate = time::SvTimeToParameters(reinterpret_cast<const SvTime*>(packet.m_Time));
            StartTimer(packet.GetMinutes());
            break;
        }
        if (packet.GetFlag()) {
            if (state.isEnded) {
                break;
            }
            EndWeeding();
            m_Date = time::SvTimeToParameters(reinterpret_cast<const SvTime*>(packet.m_Time));
            s_EndDate = m_Date;
            break;
        }
        if (mode == Packet::PACKET_MODE_ENDED) {
            break;
        }
        if (mode == Packet::PACKET_MODE_STOPPED) {
            if (state.isEnded) {
                break;
            }
            state.counts[0] = packet.GetCount(0);
            EndWeeding();
            m_Date = s_EndDate = time::SvTimeToParameters(reinterpret_cast<const SvTime*>(packet.m_Time));
            break;
        }
        if (mode == Packet::PACKET_MODE_NONE) {
            CancelInline();
        }
        break;
    case MODE_TOUR:
        if (state.isEnded) {
            break;
        }
        if (command != Packet::COMMAND_TOUR) {
            CancelInline();
            break;
        }
        if (mode == Packet::PACKET_MODE_ENDED) {
            break;
        }
        if (mode == Packet::PACKET_MODE_STOPPED || mode == Packet::PACKET_MODE_NONE) {
            FinishTourInline();
        }
        break;
    }
    state.isReceiving = false;
}

// 0x002927F8 (name is ours)
u8 BsTimeBelWindow::GetMoneyKind()
{
    BsTimeBelWindow* window = s_State.pWindow;
    if (window != NULL && window->m_Money.m_IsShown) {
        return s_State.moneyKind;
    }
    return MONEY_KIND_NONE;
}

// 0x00292824 (name is ours)
void BsTimeBelWindow::Setup(bool isStart)
{
    State& state = s_State;
    bool isSend = false;
    m_EndDate = s_EndDate;
    m_StartDate = s_StartDate;
    Packet packet;
    packet.Load(netgame::GetState(STATE_ID));
    if (state.mode != MODE_NONE) {
        m_pColon = m_TimerLayout.FindTextBox("T_cnm_00");
        m_pColonShadow = m_TimerLayout.FindTextBox("S_cnm_00");
        state.isCountdown = isStart;
        if (state.mode == MODE_TOUR) {
            const u8 tourKinds[isfactory::TOUR_TYPE_NUM] = {
                KIND_HIDE_AND_SEEK, KIND_NONE, KIND_FISH, KIND_BUG,    KIND_BALLOON, KIND_TREASURE,
                KIND_NONE,          KIND_NONE, KIND_NONE, KIND_FOSSIL, KIND_DIVE,    KIND_NONE,
            };
            const isfactory::TourType type = ::GetTourType(TourData::s_pInstance->m_Tour);
            if ((type == isfactory::TOUR_TYPE_FISHING || type == isfactory::TOUR_TYPE_INSECT_CATCHING ||
                 type == isfactory::TOUR_TYPE_DIVING) &&
                TourData::s_pInstance->m_Unknown1D == 1) {
                m_Kind = KIND_BELL;
                if (type == isfactory::TOUR_TYPE_FISHING) {
                    m_SubKind = 0;
                } else if (type == isfactory::TOUR_TYPE_INSECT_CATCHING) {
                    m_SubKind = 1;
                } else {
                    m_SubKind = 2;
                }
            } else {
                m_Kind = tourKinds[type];
            }
            const u32 tourSounds[isfactory::TOUR_TYPE_NUM] = {
                0, 0, SE_SYS_TOUR_FISH_COUNT, SE_SYS_TOUR_INSECT_COUNT, SE_SYS_TOUR_BALLOON_SCORE,
                SE_SYS_TOUR_TREASURE_COUNT, 0, 0, 0, 0, SE_SYS_TOUR_DIVE_COUNT, 0,
            };
            m_NumberA.m_Sound = tourSounds[type];
        } else {
            const u8 modeKinds[MODE_NUM] = {KIND_NUM, KIND_NONE, KIND_FISH_BUG, KIND_WEED, KIND_NUM};
            m_Kind = modeKinds[state.mode];
        }
        state.hasCounter = m_Kind != KIND_NONE;
        state.isLimited = m_Kind == KIND_BALLOON || m_Kind == KIND_TREASURE;
        const s32 digits[KIND_NUM] = {0, 2, 3, 3, 4, 3, 2, 3, 6, 0, 0};
        const s32 kindDigits = digits[m_Kind];
        m_pMinutes = m_TimerLayout.FindTextBox("T_tim_00");
        m_pMinutesShadow = m_TimerLayout.FindTextBox("S_tim_00");
        for (s32 i = 0; i < KIND_NUM; i++) {
            if (m_pKindPanes[i] != NULL) {
                SetFlagVisible(m_pKindPanes[i], m_Kind == i);
            }
        }
        m_TreasureNum = TourData::s_pInstance->m_TreasurePairNum;
        m_Max = s_KindMax[m_Kind];
        if (m_Kind == KIND_BELL) {
            SetFlagVisible(m_pBellPanes[0], m_SubKind == 0);
            SetFlagVisible(m_pBellPanes[1], m_SubKind == 1);
            SetFlagVisible(m_pBellPanes[2], m_SubKind == 2);
        }
        s32 start = 0;
        if (m_Kind == KIND_FOSSIL || m_Kind == KIND_HIDE_AND_SEEK) {
            if (m_Kind == KIND_FOSSIL) {
                for (u32 i = 0; i < 9; i++) {
                    SetFlagVisible(m_Marks[i].m_pPane, i < m_TreasureNum);
                    m_Marks[i].m_IsActive = false;
                    m_Marks[i].m_Anim.SetFrame(0.0f);
                    m_Marks[i].m_pLayout->m_IsAnimationChanged = true;
                    m_Marks[i].m_SavedScore = 0;
                }
            } else {
                for (u32 i = 0; i < 4; i++) {
                    SetFlagVisible(m_HideMarks[i].m_pPane, i < m_TreasureNum);
                    m_HideMarks[i].m_IsActive = false;
                    m_HideMarks[i].m_Anim.SetFrame(0.0f);
                    m_HideMarks[i].m_pLayout->m_IsAnimationChanged = true;
                    m_HideMarks[i].m_SavedScore = 0;
                }
            }
            m_TimerLayout.BindAnimation(&m_TimerBalloon);
            m_TimerBalloon.SetFrame(0.0f);
            m_TimerLayout.ssys::ma::lyt::Layout::Animate();
            m_TimerLayout.UnbindAnimation(&m_TimerBalloon);
        } else if (m_Kind == KIND_TREASURE) {
            start = TourData::s_pInstance->m_TreasurePairNum;
        } else {
            if (state.mode == MODE_WEED) {
                start = state.counts[0];
                if (start == 0) {
                    m_Date = s_EndDate;
                    m_EndDate = m_Date;
                    DrawTimer();
                    if (isStart) {
                        SvPlayer* player = SvGetCurrentPlayer();
                        const s32 minutes = m_Date.hour != 0 ? 60 : m_Date.minute;
                        player->specialMail.unk_0x3C = minutes;
                        state.seconds = minutes;
                    }
                }
                state.isCountdown = false;
            } else {
                if (state.mode == MODE_TIMER) {
                    if (isStart) {
                        state.counts[0] = 0;
                        state.counts[1] = 0;
                        state.counts[2] = 0;
                    }
                    if ((!netgame::IsMultiPlayer() || packet.IsForMe()) && isStart) {
                        BsTelop::ShowTelop(BsTelop::TELOP_TIMER_START);
                    }
                }
                m_NumberA.m_Step = 0;
                m_NumberA.m_SavedScore = 0;
                m_NumberA.m_Target = 0;
                m_NumberA.m_Value = 0;
                m_NumberC.m_Step = 0;
                m_NumberC.m_SavedScore = 0;
                m_NumberC.m_Target = 0;
                m_NumberC.m_Value = 0;
                m_NumberB.m_Step = 0;
                m_NumberB.m_SavedScore = 0;
                m_NumberB.m_Target = 0;
                m_NumberB.m_Value = 0;
            }
        }
        const bool isTour = state.mode == MODE_TOUR && TourData::s_pInstance->m_Unknown1D == 1;
        sead::FixedSafeString<256> name;
        const char* const* names = s_CountNames[m_Kind];
        if (names[0] == NULL) {
            m_pCountA = NULL;
        } else {
            name.format("T_count_%s", names[0]);
            m_pCountA = m_TimerLayout.FindTextBox(name.getCString());
        }
        m_NumberA.Setup(start, m_pCountA, isTour, kindDigits);
        if (s_CountNames[m_Kind][1] == NULL) {
            m_pCountC = NULL;
        } else {
            name.format("T_count_%s", s_CountNames[m_Kind][1]);
            m_pCountC = m_TimerLayout.FindTextBox(name.getCString());
        }
        m_NumberC.Setup(start, m_pCountC, isTour, kindDigits);
        if (s_CountNames[m_Kind][2] == NULL) {
            m_pCountB = NULL;
        } else {
            name.format("T_count_%s", s_CountNames[m_Kind][2]);
            m_pCountB = m_TimerLayout.FindTextBox(name.getCString());
        }
        m_NumberB.Setup(start, m_pCountB, isTour, kindDigits);
        m_BlinkCounter = 60;
        SetColonVisible(true);
        m_TimerLayout.m_IsAnimationChanged = true;
        if (isStart && state.mode != MODE_TOUR && packet.IsForMe()) {
            SoundMgr::PlaySound(SE_SYS_TIMER_START);
        }
    } else {
        m_pMinutes = m_ClockLayout.FindTextBox("T_minute_00");
        m_pMinutesShadow = m_ClockLayout.FindTextBox("S_minute_00");
        if (netgame::IsMultiPlayer() && netgame::IsHost()) {
            packet.SetCommand(Packet::COMMAND_NONE);
            isSend = true;
        }
        m_pColon = m_ClockLayout.FindTextBox("T_coron_00");
        m_pColonShadow = m_ClockLayout.FindTextBox("S_coron_00");
    }
    m_WaitCounter = 0;
    state.isEnded = false;
    if (isStart && state.mode != MODE_NONE && netgame::IsMultiPlayer() && netgame::IsHost()) {
        packet.SetPlayers();
        packet.SetFlag(false);
        packet.ClearCounts();
        if (state.mode == MODE_NONE || state.mode == MODE_HIDE_AND_SEEK) {
            packet.ClearCommand();
            packet.ClearMode();
        } else {
            packet.SetMode(Packet::PACKET_MODE_STARTED);
            time::SvTimeSet(reinterpret_cast<SvTime*>(packet.m_Time), m_EndDate);
            if (state.mode == MODE_TIMER) {
                packet.SetCommand(Packet::COMMAND_TIMER);
                packet.SetMinutes(m_StartDate.minute);
            } else if (state.mode == MODE_WEED) {
                packet.SetCommand(Packet::COMMAND_WEED);
                packet.SetCount(state.counts[0]);
            } else {
                packet.SetCommand(Packet::COMMAND_TOUR);
                packet.SetMinutes(m_StartDate.minute);
            }
        }
        isSend = true;
    }
    if (isSend) {
        netgame::UpdateState(STATE_ID, &packet, true);
    }
}

// 0x00293168 (name is ours)
bool BsTimeBelWindow::IsMoneyShown()
{
    BsTimeBelWindow* window = s_State.pWindow;
    if (window == NULL) {
        return false;
    }
    return window->m_Money.m_IsShown;
}

// 0x00293184 (name is ours)
void BsTimeBelWindow::StartTour(s8 minutes)
{
    StartTourInline(minutes);
}

// 0x0029323C (name is ours) the money of the talk of a villager goes
void BsTimeBelWindow::HideMoneyOfTalk(NpcTalkRecept* recept)
{
    if (!recept->m_Flags.Test(NpcTalkRecept::FLAG_MONEY_7)) {
        return;
    }
    recept->m_Flags.Set(NpcTalkRecept::FLAG_MONEY_7, false);
    HideMoney();
}

// 0x00293264 (name is ours)
bool BsTimeBelWindow::HideMoney()
{
    State& state = s_State;
    if (state.isMoneyShown) {
        state.isMoneyShown = false;
        return true;
    }
    return false;
}

// 0x00293288 (name is ours)
void BsTimeBelWindow::AddCount1()
{
    State& state = s_State;
    if (state.mode == MODE_TIMER && !state.isEnded) {
        state.counts[1]++;
        if (state.counts[1] >= 1000) {
            state.counts[1] = 999;
        }
    }
}

// 0x002932C4 (name is ours)
void BsTimeBelWindow::StopLocal()
{
    State& state = s_State;
    state.nextMode = MODE_NONE;
    state.mode = MODE_NONE;
    state.isEnded = true;
}

// 0x002932E4 (name is ours)
bool BsTimeBelWindow::IsWeeding()
{
    const u8& flags = GetGardenPlus()->data.townData.weedingFlags;
    const State& state = s_State;
    if (state.mode == MODE_WEED && state.counts[0] > 0 && !state.isEnded && (flags & 0x08) != 0 && (flags & 0x40) == 0) {
        return true;
    }
    return false;
}

// 0x00293348 (name is ours)
bool BsTimeBelWindow::ShowMoneyAtOnce(u8 kind)
{
    State& state = s_State;
    if (state.isMoneyShown) {
        return false;
    }
    state.isMoneyAtOnce = true;
    state.isMoneyShown = true;
    state.moneyKind = kind;
    return true;
}

// 0x00293378 (name is ours)
bool BsTimeBelWindow::ChangeMoney(u8 kind)
{
    State& state = s_State;
    if (state.isMoneyShown) {
        if (kind != state.moneyKind) {
            state.moneyKind = kind;
            return true;
        }
        return false;
    }
    state.isMoneyShown = true;
    state.moneyKind = kind;
    return true;
}

// 0x002933BC (name is ours)
void BsTimeBelWindow::DrawHour0To11()
{
    s32 hour = m_Date.hour;
    if (hour >= 12) {
        hour -= 12;
    }
    DrawNumber(hour, script::NumberFormat::PAD_ZERO_LEFT, m_pHour, m_pHourShadow);
}

// 0x002933EC (name is ours)
void BsTimeBelWindow::SetColonVisible(bool visible)
{
    m_pColon->m_Alpha = visible ? 255 : 0;
    m_pColonShadow->m_Alpha = visible ? 255 : 0;
    if (s_State.mode == MODE_NONE) {
        m_ClockLayout.m_IsAnimationChanged = true;
    } else {
        m_TimerLayout.m_IsAnimationChanged = true;
    }
}

// 0x00293430 (name is ours)
void BsTimeBelWindow::State_ClockIn()
{
    if (m_ClockIn.IsDone()) {
        m_ClockLayout.UnbindAnimation(&m_ClockIn, m_pClockGroup, false);
        Change(&BsTimeBelWindow::State_Wait);
        return;
    }
    m_ClockIn.IncreaseFrame();
    m_ClockLayout.m_IsAnimationChanged = true;
}

// 0x00293490 (name is ours)
void BsTimeBelWindow::State_TimerIn()
{
    if (m_TimerIn.IsDone()) {
        m_TimerLayout.UnbindAnimation(&m_TimerIn);
        Change(&BsTimeBelWindow::State_Wait);
        return;
    }
    m_TimerIn.IncreaseFrame();
    m_TimerLayout.m_IsAnimationChanged = true;
}

// 0x002934E8 (name is ours)
void BsTimeBelWindow::Trans_ClockIn()
{
    SetFlagVisible(m_pTimePane, true);
    s_State.isShown = true;
    m_ClockLayout.BindAnimation(&m_ClockIn, m_pClockGroup, false);
    m_ClockIn.SetFrame(0.0f);
    m_ClockLayout.m_IsAnimationChanged = true;
}

// 0x00293548 (name is ours)
void BsTimeBelWindow::Trans_TimerIn()
{
    SetFlagVisible(m_pTimerPane, true);
    s_State.isShown = true;
    m_TimerLayout.BindAnimation(&m_TimerIn);
    m_TimerIn.SetFrame(0.0f);
    m_TimerLayout.m_IsAnimationChanged = true;
}

// 0x002935A0 (name is ours)
s32 BsTimeBelWindow::GetTourSeconds()
{
    return s_State.mode == MODE_TOUR ? s_State.seconds : -1;
}

// 0x002935BC (name is ours)
void BsTimeBelWindow::EndWeeding()
{
    State& state = s_State;
    if (IsRemote()) {
        return;
    }
    if (netgame::IsMultiPlayer() && netgame::IsHost()) {
        SendMode(Packet::PACKET_MODE_STOPPED);
    }
    if (state.mode == MODE_WEED && state.counts[0] > 0) {
        state.nextMode = MODE_NONE;
        BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_STOP_2);
        SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
        state.isEnded = true;
        return;
    }
    state.nextMode = MODE_NONE;
}

// 0x002936A0 (name is ours)
void BsTimeBelWindow::State_ClockOut()
{
    if (m_ClockOut.IsDone()) {
        m_ClockLayout.UnbindAnimation(&m_ClockOut, m_pClockGroup, false);
        s_State.isShown = false;
        SetFlagVisible(m_pTimePane, false);
        m_BlinkCounter = 0;
        Change(&BsTimeBelWindow::State_Wait);
        return;
    }
    m_ClockOut.IncreaseFrame();
    m_ClockLayout.m_IsAnimationChanged = true;
}

// 0x00293724 (name is ours)
void BsTimeBelWindow::State_TimerOut()
{
    if (m_TimerOut.IsDone()) {
        m_TimerLayout.UnbindAnimation(&m_TimerOut);
        s_State.isShown = false;
        SetFlagVisible(m_pTimerPane, false);
        Change(&BsTimeBelWindow::State_Wait);
        return;
    }
    m_TimerOut.IncreaseFrame();
    m_TimerLayout.m_IsAnimationChanged = true;
}

// 0x0029379C (name is ours)
void BsTimeBelWindow::Trans_ClockOut()
{
    m_ClockLayout.BindAnimation(&m_ClockOut, m_pClockGroup, false);
    m_ClockOut.SetFrame(0.0f);
    m_ClockLayout.m_IsAnimationChanged = true;
}

// 0x002937DC (name is ours)
void BsTimeBelWindow::Trans_TimerOut()
{
    m_TimerLayout.BindAnimation(&m_TimerOut);
    m_TimerOut.SetFrame(0.0f);
    m_TimerLayout.m_IsAnimationChanged = true;
}

// 0x00293814 (name is ours)
void BsTimeBelWindow::ClearPlayersOfPacket()
{
    Packet packet;
    packet.Load(netgame::GetState(STATE_ID));
    packet.ClearMissingPlayers();
    netgame::UpdateState(STATE_ID, &packet, true);
}

// 0x00293854 (name is ours)
void BsTimeBelWindow::StartWeeding()
{
    State& state = s_State;
    if (IsRemote()) {
        return;
    }
    if (state.mode != MODE_NONE && state.mode != MODE_TIMER) {
        return;
    }
    state.nextMode = MODE_WEED;
    if (state.isReceiving) {
        s_StartDate = s_EndDate;
        time::AddHours(&s_StartDate, -1);
        state.counts[0] = 0;
        state.counts[1] = 0;
        return;
    }
    state.counts[0] = Func114B08();
    state.counts[1] = 0;
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    s_EndDate = *now;
    s_StartDate = *now;
    time::AddHours(&s_EndDate, 1);
    if (state.counts[0] != 0) {
        BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_START);
        return;
    }
    time::SetHour(&s_EndDate, 0);
    time::SetMinute(&s_EndDate, 0);
    time::SetSecond(&s_EndDate, 0);
    BsTelop::ShowTelop(BsTelop::TELOP_WEEDING_STOP);
    SoundMgr::PlaySound(SE_SYS_TIMER_TIMEUP);
}

// 0x00293988 (name is ours)
void BsTimeBelWindow::EndWeedingEvent()
{
    u8& flags = GetGardenData()->townData.weedingFlags;
    if ((flags & 0x08) != 0) {
        flags |= 0x40;
    }
    StopInline();
}

// 0x00293A30 slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result BsTimeBelWindow::Draw()
{
    if (!m_IsDisabled) {
        if (s_State.isShown) {
            if (s_State.mode == MODE_NONE || m_Money.m_IsShown) {
                ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ClockLayout, false);
                if (s_State.mode == MODE_NONE) {
                    return oml::framework::RESULT_SUCCESS;
                }
            }
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_TimerLayout, false);
        } else if (m_Money.m_IsShown == true) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ClockLayout, false);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00293ACC slot 0x0C | slot vf_0x0C of oml::framework::Process
oml::framework::Result BsTimeBelWindow::Initialize()
{
    State& state = s_State;
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) || netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        if (stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA) {
            m_IsDisabled = true;
            return oml::framework::RESULT_SUCCESS;
        }
    }
    m_IsDisabled = false;
    state.isShown = false;
    m_ResAcc.SetData(s_File.m_pData, ".");
    if (state.mode == MODE_TOUR) {
        if (BsTourMgr::GetState() != BsTourMgr::STATE_PLAY ||
            ::GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_NONE) {
            StopInline();
            state.isEnded = false;
        }
    }
    m_IsTour = stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) ||
               stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent());
    m_ClockLayout.SetArcResAccReader(&m_ResAcc);
    m_TimerLayout.SetArcResAccReader(&m_ResAcc);
    m_ResAcc.GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    m_ResAcc.GetResourceAccessorVRAM()->RegistFont(font::Mgr::s_pInstance->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                   font::Mgr::s_pInstance->GetFont(font::GARDEN_RUBY));
    m_ResAcc.GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_NO_F16)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_NO_F16));
    m_ClockLayout.Build("time_bel_win.bclyt", NULL, 0x5510);
    g_FormatBuffer.format("%s.bclyt", "event_timer");
    m_TimerLayout.Build(g_FormatBuffer.getCString(), NULL, 0x5000);
    m_ClockLayout.m_Layer = 0x80;
    m_TimerLayout.m_Layer = 0x80;
    g_FormatBuffer.format("%s_%s.bclan", "time_bel_win", "in");
    m_ClockIn.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    g_FormatBuffer.format("%s_%s.bclan", "event_timer", "in_timer_00");
    m_TimerIn.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    g_FormatBuffer.format("%s_%s.bclan", "time_bel_win", "out");
    m_ClockOut.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    g_FormatBuffer.format("%s_%s.bclan", "event_timer", "out_timer_00");
    m_TimerOut.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    g_FormatBuffer.format("%s_%s.bclan", "event_timer", "change");
    m_TimerChange.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    g_FormatBuffer.format("%s_%s.bclan", "event_timer", "swich");
    m_TimerSwitch.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    g_FormatBuffer.format("%s_%s.bclan", "event_timer", "bln");
    m_TimerBalloon.Initialize(g_FormatBuffer.getCString(), &m_ResAcc);
    m_TimerLayout.BindAnimation(&m_TimerBalloon);
    m_TimerBalloon.SetFrame(netgame::GetMyPlayerNo());
    m_TimerLayout.ssys::ma::lyt::Layout::Animate();
    m_TimerLayout.UnbindAnimation(&m_TimerBalloon);
    const s32 region = GetRegion();
    if (region == event::REGION_JAPAN || region == event::REGION_AMERICA_ENGLISH || region == event::REGION_KOREA) {
        m_pMonth = m_ClockLayout.FindTextBox("T_month");
        m_pDay = m_ClockLayout.FindTextBox("T_day");
    } else if (region == event::REGION_EUROPE_GERMAN) {
        m_pMonth = m_ClockLayout.FindTextBox("T_Ger_month");
        m_pDay = m_ClockLayout.FindTextBox("T_month");
    } else {
        m_pMonth = m_ClockLayout.FindTextBox("T_day");
        m_pDay = m_ClockLayout.FindTextBox("T_month");
    }
    if (GetRegion() == event::REGION_EUROPE_GERMAN) {
        SetFlagVisible(m_ClockLayout.FindPane("T_slsh"), false);
        SetFlagVisible(m_ClockLayout.FindPane("T_day"), false);
    } else {
        SetFlagVisible(m_ClockLayout.FindPane("T_Ger_month"), false);
        SetFlagVisible(m_ClockLayout.FindPane("T_Ger_slsh_00"), false);
        SetFlagVisible(m_ClockLayout.FindPane("T_Ger_slsh_01"), false);
        nw::lyt::TextBox* slash = m_ClockLayout.FindTextBox("T_slsh");
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&m_Word, "SYS_2D_UI", SYS_2D_UI_SETUP_TIME_DATE_SEPARATOR, 0);
        script::UiMgr::s_pInstance->End();
        slash->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
    }
    m_pWeekday = m_ClockLayout.FindTextBox("T_yobi");
    m_pHour = m_ClockLayout.FindTextBox("T_time_00");
    m_pHourShadow = m_ClockLayout.FindTextBox("S_time_00");
    m_pSeconds = m_TimerLayout.FindTextBox("T_min_00");
    m_pSecondsShadow = m_TimerLayout.FindTextBox("S_min_00");
    nw::lyt::TextBox* colon = m_TimerLayout.FindTextBox("T_cnm_00");
    nw::lyt::TextBox* colonShadow = m_TimerLayout.FindTextBox("S_cnm_00");
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&m_Word, "SYS_2D_UI", SYS_2D_UI_TIME_SEPARATOR, 0);
    script::UiMgr::s_pInstance->End();
    colon->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
    colonShadow->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
    m_pAmPm = m_ClockLayout.FindTextBox("T_time_ampm_00");
    m_pAmPmShadow = m_ClockLayout.FindTextBox("S_time_ampm_00");
    m_pClockGroup = m_ClockLayout.FindGroup("G_clock");
    m_pTimePane = m_ClockLayout.FindPane("N_time");
    SetFlagVisible(m_pTimePane, false);
    m_pTimerPane = m_TimerLayout.FindPane("N_timer");
    SetFlagVisible(m_pTimerPane, false);
    for (s32 i = 0; i < KIND_NUM; i++) {
        if (s_KindPanes[i] == NULL) {
            m_pKindPanes[i] = NULL;
        } else {
            m_pKindPanes[i] = m_TimerLayout.FindPane(s_KindPanes[i]);
        }
    }
    for (s32 i = 0; i < 3; i++) {
        m_pBellPanes[i] = m_TimerLayout.FindPane(s_BellPanes[i]);
    }
    for (s32 i = 0; i < 9; i++) {
        m_Marks[i].Setup(&m_ResAcc, &m_TimerLayout, "fsl", i + 1);
    }
    for (s32 i = 0; i < 4; i++) {
        m_HideMarks[i].Setup(&m_ResAcc, &m_TimerLayout, "kaku", i + 1);
        if (i != 0) {
            m_HideMarks[i].m_Sound = SE_SYS_TOUR_HIDE_COUNT;
        }
    }
    m_IsAmPmHidden = false;
    nw::lyt::Pane* timeSet = m_ClockLayout.FindPane("N_time_set");
    nw::lyt::Pane* amPmSet = m_ClockLayout.FindPane("N_ampm_set");
    const u32 regionIndex = GetRegionIndex();
    if (regionIndex == REGION_INDEX_JAPAN) {
        m_DrawHour = &BsTimeBelWindow::DrawHour0To11;
    } else if (regionIndex == REGION_INDEX_KOREA) {
        m_DrawHour = &BsTimeBelWindow::DrawHour12;
    } else {
        amPmSet->SetTranslate(m_ClockLayout.FindPane("N_ampm_pos_00")->m_Translate);
        const s32 regionOfGame = GetRegion();
        nw::lyt::Pane* position;
        if (regionOfGame == event::REGION_AMERICA_ENGLISH) {
            m_DatePadMode = script::NumberFormat::PAD_NONE;
            m_DrawHour = &BsTimeBelWindow::DrawHour12;
            position = m_ClockLayout.FindPane("N_time_pos_00");
        } else {
            m_DatePadMode = script::NumberFormat::PAD_ZERO_LEFT;
            if (regionOfGame == event::REGION_EUROPE_ENGLISH) {
                m_DrawHour = &BsTimeBelWindow::DrawHour12;
                position = m_ClockLayout.FindPane("N_time_pos_00");
            } else {
                m_DrawHour = &BsTimeBelWindow::DrawHour24;
                position = m_ClockLayout.FindPane("N_time_pos_01");
                SetFlagVisible(amPmSet, false);
            }
        }
        timeSet->SetTranslate(position->m_Translate);
    }
    m_Money.Setup(&m_ResAcc, &m_ClockLayout);
    if (state.mode == MODE_HIDE_AND_SEEK && !state.isEnded) {
        if (stage::GetPrevious() == stage::NAME_MINI_GAME_0 || stage::GetPrevious() == stage::NAME_MINI_GAME_1) {
            if (Func2FB6DC(*time::GetCurrentDate(), s_EndDate)) {
                state.nextMode = MODE_NONE;
                state.mode = MODE_NONE;
                state.isEnded = true;
            }
        }
    }
    Setup(false);
    m_ClockLayout.BindAnimation(&m_ClockIn, m_pClockGroup, false);
    m_ClockIn.SetFrame(0.0f);
    m_ClockLayout.ssys::ma::lyt::Layout::Animate();
    m_ClockLayout.UnbindAnimation(&m_ClockIn, m_pClockGroup, false);
    state.isShown = false;
    m_BlinkCounter = 0;
    UpdateClock();
    m_IsAm = true;
    if (state.mode == MODE_NONE) {
        DrawClock();
    } else {
        DrawTimer();
    }
    DrawDate();
    Start("BsTimeBelWindow", s_StateInfos, 5);
    state.pWindow = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002947AC (name is ours)
void BsTimeBelWindow::PlayCountdownSound()
{
    State& state = s_State;
    const s32 second = m_Date.second;
    const s32 minute = m_Date.hour != 0 ? 60 : m_Date.minute;
    if (state.mode == MODE_WEED) {
        if (minute == 60) {
            return;
        }
    } else if (minute == 0 && second == 0) {
        return;
    }
    u32 sound;
    if (state.mode != MODE_WEED) {
        if (minute == 0) {
            if (second <= 10) {
                SoundMgr::PlaySound(SE_SYS_TIMER_COUNT);
                return;
            }
        } else if (minute == 1 && second == 0) {
            if (state.mode == MODE_TOUR) {
                return;
            }
            state.isCountdown = true;
            SoundMgr::PlaySound(SE_SYS_TIMER_NOTICE);
            return;
        }
        if (state.mode == MODE_TOUR) {
            if (minute == 0 && second >= 24 && second <= 29) {
                sound = s_TourCountdownSounds[second - 24];
                goto play;
            }
            goto countdown;
        }
        if (state.mode != MODE_WEED) {
            goto countdown;
        }
    }
    if (minute == 0 && second != 0 && second <= 6) {
        sound = s_WeedCountdownSounds[second - 1];
        goto play;
    }
countdown:
    if (!state.isCountdown || second < 54 || second > 59) {
        return;
    }
    sound = s_CountdownSounds[second - 54];
    if (second == 54) {
        state.isCountdown = false;
    }
play:
    if (sound != 0) {
        SoundMgr::PlaySound(static_cast<SeID>(sound));
    }
}

// 0x002948FC (name is ours)
void BsTimeBelWindow::CancelHideAndSeek()
{
    if (s_State.mode == MODE_HIDE_AND_SEEK) {
        s_State.nextMode = MODE_NONE;
    }
}

// 0x00294918 slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result BsTimeBelWindow::Calc()
{
    State& state = s_State;
    if (m_IsDisabled) {
        if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
            return oml::framework::RESULT_SUCCESS;
        }
        if (stage::GetCurrent() == stage::NAME_SAVE) {
            return oml::framework::RESULT_SUCCESS;
        }
        if (netgame::IsMultiPlayer() && !netgame::IsHost()) {
            return oml::framework::RESULT_SUCCESS;
        }
        if (state.mode == MODE_NONE) {
            return oml::framework::RESULT_SUCCESS;
        }
        if (!Func2FB6DC(*time::GetCurrentDate(), s_EndDate)) {
            return oml::framework::RESULT_SUCCESS;
        }
        state.nextMode = MODE_NONE;
        state.mode = MODE_NONE;
        state.isEnded = true;
        if (netgame::IsMultiPlayer()) {
            Packet packet;
            packet.Load(netgame::GetState(STATE_ID));
            packet.SetCommand(Packet::COMMAND_NONE);
            netgame::UpdateState(STATE_ID, &packet, true);
        }
        return oml::framework::RESULT_SUCCESS;
    }
    m_ClockLayout.m_IsAnimationChanged = false;
    m_TimerLayout.m_IsAnimationChanged = false;
    if (state.nextMode != MODE_NUM) {
        if (state.isShown) {
            if (state::Mode<BsTimeBelWindow>::GetState() == &BsTimeBelWindow::State_Wait) {
                if (state.mode != MODE_NONE) {
                    Change(&BsTimeBelWindow::State_TimerOut);
                } else {
                    Change(&BsTimeBelWindow::State_ClockOut);
                }
            }
        } else {
            state.mode = state.nextMode;
            Setup(true);
            state.nextMode = MODE_NUM;
        }
    }
    if (netgame::IsMultiPlayer()) {
        UpdateNet();
    }
    const nn::fnd::DateTimeParameters date = m_Date;
    UpdateClock();
    if (state.mode != MODE_NONE) {
        if (date.minute != m_Date.minute || date.second != m_Date.second) {
            DrawTimer();
            if (date.second != m_Date.second) {
                PlayCountdownSound();
                m_BlinkCounter = 0;
            }
        }
    } else {
        if (date.minute != m_Date.minute || date.hour != m_Date.hour) {
            DrawClock();
        }
        if (date.second != m_Date.second) {
            m_BlinkCounter = 0;
        }
        if (!event::Func314104(date, m_Date)) {
            DrawDate();
        }
    }
    UpdateCounters();
    m_Money.Update();
    Call();
    if ((!state.isEnded || m_BlinkCounter <= 12) &&
        !(state.mode == MODE_WEED && (state.counts[0] <= 0 || m_Date.hour == 1)) && state.isShown) {
        if (--m_BlinkCounter <= 0) {
            m_BlinkCounter = 30;
            SetColonVisible(true);
        } else if (m_BlinkCounter == 12) {
            SetColonVisible(false);
        }
    }
    if (m_TimerSwitch.IsBound()) {
        if (m_TimerSwitch.IsDone()) {
            m_TimerLayout.UnbindAnimation(&m_TimerSwitch);
        } else {
            m_TimerSwitch.IncreaseFrame();
            m_TimerLayout.m_IsAnimationChanged = true;
        }
    }
    if (m_ClockLayout.m_IsAnimationChanged) {
        m_ClockLayout.Animate();
    }
    if (m_TimerLayout.m_IsAnimationChanged) {
        m_TimerLayout.Animate();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00294D68 (name is ours)
bool BsTimeBelWindow::LoadArchive()
{
    return s_File.Read(sead::SafeStringBase<char>("Layout/Menu/time_bel_win.arc"),
                       ssys::ma::lyt::GetDeviceAllocator()->m_pHeap, 128);
}

// 0x00294DC8 slot 0x18 | slot vf_0x18 of oml::framework::Process
oml::framework::Result BsTimeBelWindow::Finalize()
{
    State& state = s_State;
    state.pWindow = NULL;
    if (m_IsDisabled) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_ClockLayout.UnbindAllAnimation();
    m_TimerLayout.UnbindAllAnimation();
    state.isMoneyAtOnce = false;
    state.isMoneyShown = false;
    state.isShown = false;
    if (state.isEnded && !(state.mode == MODE_WEED && state.counts[0] != 0)) {
        state.nextMode = MODE_NONE;
        state.mode = MODE_NONE;
        state.isEnded = false;
    }
    m_ResAcc.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00294E4C (name is ours)
void BsTimeBelWindow::StopTimer()
{
    State& state = s_State;
    if (state.mode != MODE_TIMER || state.isEnded) {
        return;
    }
    if (IsRemote()) {
        Packet packet;
        packet.Load(netgame::GetState(STATE_ID));
        if (packet.GetRequest() == Packet::REQUEST_NONE) {
            packet.SetRequest(Packet::REQUEST_STOP_TIMER);
        }
        netgame::UpdateState(STATE_ID, &packet, true);
        return;
    }
    state.isEnded = true;
    BsTelop::ShowTelop(BsTelop::TELOP_TIMER_STOP);
    SoundMgr::PlaySound(SE_SYS_TIMER_STOP);
    if (netgame::IsMultiPlayer() && netgame::IsHost()) {
        SendMode(Packet::PACKET_MODE_STOPPED);
    }
    ShowTimerResult();
}

// 0x002950F8 (name is ours)
void BsTimeBelWindow::DrawDate()
{
    DrawNumber(m_Date.month, m_DatePadMode, m_pMonth, NULL);
    DrawNumber(m_Date.day, m_DatePadMode, m_pDay, NULL);
    const u8 weekLabels[8] = {
        STR_WEEK_SHORT_SUNDAY,   STR_WEEK_SHORT_MONDAY, STR_WEEK_SHORT_TUESDAY,  STR_WEEK_SHORT_WEDNESDAY,
        STR_WEEK_SHORT_THURSDAY, STR_WEEK_SHORT_FRIDAY, STR_WEEK_SHORT_SATURDAY, STR_WEEK_SHORT_MONDAY,
    };
    script::StrMgr::s_pInstance->GetString(&m_Word, "STR_Week", weekLabels[m_Date.dayOfWeek]);
    m_pWeekday->SetString(reinterpret_cast<const wchar_t*>(m_Text), 0);
}

// 0x00295194 (name is ours)
void BsTimeBelWindow::MoneyProc::Setup(const ssys::ma::lyt::ResAccInterface* resAcc, ::Layout* layout)
{
    m_IsShown = IsMoneyShown();
    m_pLayout = layout;
    m_Counter.Setup(layout, resAcc);
    m_pPane = m_pLayout->FindPane("N_bell");
    SetFlagVisible(m_pPane, m_IsShown);
    Start("BsTimeBelWindow::MoneyProc", s_StateInfos, 4);
}

// 0x00295270 (name is ours)
void BsTimeBelWindow::MoneyProc::State_Wait()
{
    // empty (in the original too)
}

// 0x00295274 (name is ours)
void BsTimeBelWindow::MoneyProc::Trans_Wait()
{
    // empty (in the original too)
}

// 0x00295278 (name is ours)
void BsTimeBelWindow::MoneyProc::State_Count()
{
    MoneyCounter& counter = m_Counter;
    const bool isChanged = counter.m_Value != counter.m_Target;
    const bool isDone = ssys::ma::Chase(&counter.m_Value, counter.m_Target, counter.m_Step);
    if (isChanged) {
        if (isDone) {
            SoundMgr::PlaySound(static_cast<SeID>(s_MoneyFinishSounds[counter.m_Kind]));
        } else {
            SoundMgr::SSetHeldSoundPan(s_MoneyRollSounds[counter.m_Kind], 0.0f);
        }
    }
    counter.Draw();
    if (isDone) {
        Change(&MoneyProc::State_Wait);
    }
    m_pLayout->m_IsAnimationChanged = true;
}

// 0x00295330 (name is ours)
void BsTimeBelWindow::MoneyProc::Trans_Count()
{
    s32 difference = m_Counter.m_Target - m_Counter.m_Value;
    if (difference < 0) {
        difference = -difference;
    }
    m_Counter.m_Step = static_cast<s32>(difference * (1.0f / 15) + 0.5f);
    if (m_Counter.m_Step % 5 == 0) {
        m_Counter.m_Step--;
    }
    if (m_Counter.m_Step <= 0) {
        m_Counter.m_Step = 1;
    }
}

// 0x002953A4 (name is ours)
void BsTimeBelWindow::MoneyProc::State_In()
{
    MoneyCounter& counter = m_Counter;
    if (counter.m_IsIn) {
        if (counter.m_AnimIn.IsDone()) {
            counter.m_pLayout->UnbindAnimation(&counter.m_AnimIn, counter.m_pGroup, false);
            counter.m_IsIn = false;
            Change(&MoneyProc::State_Wait);
        } else {
            counter.m_AnimIn.IncreaseFrame();
            counter.m_pLayout->m_IsAnimationChanged = true;
        }
    }
    m_pLayout->m_IsAnimationChanged = true;
}

// 0x00295420 (name is ours)
void BsTimeBelWindow::MoneyProc::Trans_In()
{
    MoneyCounter& counter = m_Counter;
    m_IsShown = true;
    SetFlagVisible(m_pPane, true);
    if (!counter.m_IsIn) {
        counter.m_pLayout->BindAnimation(&counter.m_AnimIn, counter.m_pGroup, false);
        counter.m_AnimIn.SetFrame(0.0f);
        counter.m_pLayout->m_IsAnimationChanged = true;
        counter.m_IsIn = true;
    }
    m_pLayout->m_IsAnimationChanged = true;
}

// 0x00295490 (name is ours)
void BsTimeBelWindow::MoneyProc::State_Out()
{
    MoneyCounter& counter = m_Counter;
    if (counter.m_IsOut) {
        if (counter.m_AnimOut.IsDone()) {
            counter.m_pLayout->UnbindAnimation(&counter.m_AnimOut, counter.m_pGroup, false);
            counter.m_IsOut = false;
            m_IsShown = false;
            SetFlagVisible(m_pPane, false);
            Change(&MoneyProc::State_Wait);
        } else {
            counter.m_AnimOut.IncreaseFrame();
            counter.m_pLayout->m_IsAnimationChanged = true;
        }
    }
    m_pLayout->m_IsAnimationChanged = true;
}

// 0x00295520 (name is ours)
void BsTimeBelWindow::MoneyProc::Trans_Out()
{
    MoneyCounter& counter = m_Counter;
    if (!counter.m_IsOut) {
        counter.m_pLayout->BindAnimation(&counter.m_AnimOut, counter.m_pGroup, false);
        counter.m_AnimOut.SetFrame(0.0f);
        counter.m_IsOut = true;
    }
    m_pLayout->m_IsAnimationChanged = true;
}

// 0x00295570 (name is ours)
void BsTimeBelWindow::MoneyProc::Update()
{
    State& state = s_State;
    const bool isWait = GetState() == &MoneyProc::State_Wait;
    for (u32 i = 0; i < 5; i++) {
        if (BsMenuMgr::IsMenuOpen(s_MenuKinds[i])) {
            if (m_IsShown && isWait) {
                Change(&MoneyProc::State_Out);
            }
            goto update;
        }
    }
    if (state.isMoneyAtOnce) {
        state.isMoneyAtOnce = false;
        m_IsShown = true;
        SetFlagVisible(m_pPane, true);
        m_Counter.SetKind(state.moneyKind);
        MoneyCounter& counter = m_Counter;
        counter.m_pLayout->BindAnimation(&counter.m_AnimIn, counter.m_pGroup, false);
        counter.m_AnimIn.SetLastFrame();
        counter.m_pLayout->Animate();
        counter.m_pLayout->UnbindAnimation(&counter.m_AnimIn, counter.m_pGroup, false);
        m_pLayout->m_IsAnimationChanged = true;
    } else if (g3d::IsRendering() != true || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_CATALOG)) {
        if (m_IsShown == state.isMoneyShown) {
            if (m_IsShown && isWait && state.moneyKind != m_Counter.m_Kind) {
                Change(&MoneyProc::State_Out);
            }
        } else if (isWait) {
            if (!m_IsShown) {
                m_Counter.SetKind(state.moneyKind);
            }
            if (m_IsShown) {
                Change(&MoneyProc::State_Out);
            } else {
                Change(&MoneyProc::State_In);
            }
        }
    } else if (isWait && m_IsShown) {
        Change(&MoneyProc::State_Out);
    }
update:
    if (GetState() == &MoneyProc::State_Wait) {
        SvPlayer* player = g_PlayerWork.own.pPlayer;
        if (player != NULL) {
            m_Counter.m_Target = GetMoneyOfKind(player, m_Counter.m_Kind, m_Counter.m_Target);
            if (m_Counter.m_Value != m_Counter.m_Target) {
                if (m_IsShown) {
                    Change(&MoneyProc::State_Count);
                } else {
                    m_Counter.m_Value = m_Counter.m_Target;
                    m_Counter.Draw();
                }
            }
        }
    }
    Call();
}

// 0x0029593C slot 0x00
// 0x00295904 slot 0x04 (deleting dtor)
BsTimeBelWindow::MoneyProc::~MoneyProc()
{
    // (only the members are destroyed)
}

// 0x00295970 (name is ours)
void BsTimeBelWindow::Mark::Setup(const ssys::ma::lyt::ResAccInterface* resAcc, ::Layout* layout, const char* name, s32 no)
{
    m_pLayout = layout;
    m_No = no;
    g_FormatBuffer.format("%s_%s.bclan", "event_timer", "change");
    m_Anim.Initialize(g_FormatBuffer.getCString(), resAcc);
    sead::FixedSafeString<32> string;
    string.format("G_%s_%02d", name, m_No - 1);
    m_pGroup = m_pLayout->FindGroup(string.getCString());
    string.format("P_Mrk_%s_%02d", name, m_No - 1);
    m_pPane = m_pLayout->FindPane(string.getCString());
    m_pLayout->BindAnimation(&m_Anim, m_pGroup, false);
}

// 0x00295ACC (name is ours)
BsTimeBelWindow::Mark::Mark()
    : m_pLayout(NULL), m_pGroup(NULL), m_pPane(NULL), m_No(0), m_SavedScore(0), m_Frame(0), m_IsActive(false), m_Sound(0)
{
}

// 0x00295B00 (name is ours)
BsTimeBelWindow::Mark::~Mark()
{
    // (only the members are destroyed)
}

// 0x00295B14 (name is ours)
void BsTimeBelWindow::StartHideAndSeek()
{
    if (netgame::IsMultiPlayer() || s_State.mode == MODE_HIDE_AND_SEEK) {
        return;
    }
    s_EndDate = Func757AF4(reinterpret_cast<u8*>(GetGardenPlus()) + 0x40690, true);
    s_State.nextMode = MODE_HIDE_AND_SEEK;
    BsTelop::ShowTelop(BsTelop::TELOP_HIDE_AND_SEEK_START);
    audio::bgm::GetStageOpusMgr()->SetHideWaiting();
}

// 0x00295B8C
BsTimeBelWindow::BsTimeBelWindow()
    : m_Word(m_Text, 19), m_pMonth(NULL), m_pDay(NULL), m_pWeekday(NULL), m_pHour(NULL), m_pHourShadow(NULL),
      m_pMinutes(NULL), m_pMinutesShadow(NULL), m_pSeconds(NULL), m_pSecondsShadow(NULL), m_pAmPm(NULL),
      m_pAmPmShadow(NULL), m_pCountA(NULL), m_pCountB(NULL), m_Unknown6A0(0), m_pCountC(NULL), m_pTimePane(NULL),
      m_pTimerPane(NULL), m_pColon(NULL), m_pColonShadow(NULL), m_pClockGroup(NULL), m_DrawHour(NULL), m_BlinkCounter(0),
      m_WaitCounter(0), m_SyncCounter(0), m_Kind(KIND_NONE), m_SubKind(0), m_Max(0), m_TreasureNum(0), m_IsTour(false),
      m_IsDisabled(false), m_IsAmPmHidden(false), m_IsAm(false), m_DatePadMode(script::NumberFormat::PAD_NONE)
{
    m_Unknown664[0] = 0;
    m_Unknown664[1] = 0;
}

// 0x00295E68 slot 0x00 | slot vf_0x00 of oml::framework::Process
// 0x00295E58 (deleting dtor)
// 0x007757C4 (thunk)
// 0x007757B0 (deleting thunk)
BsTimeBelWindow::~BsTimeBelWindow()
{
    // (only the members are destroyed)
}

// 0x0081941C
template void state::Mode<BsTimeBelWindow>::Change(Func func);
// 0x0081CF90
template void state::Mode<BsTimeBelWindow::MoneyProc>::Change(Func func);
