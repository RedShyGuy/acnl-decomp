#include "Bs/dBsMenuFriendChatLog.h"

#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dChip.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dUiPhrase.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

namespace {
typedef netgame::NetGameMgr::BestFriendMgr::Message Message;

// the command cache sizes of the layouts
const u32 LIST_CMD_CACHE_SIZE = 0x10000;
const u32 BASE_CMD_CACHE_SIZE = 0x1000;
// the position of the close button
const s32 BUTTON_POSITION = 1;
// the scissor of the rows: the middle of the screen (the layout has its origin in the middle)
const f32 SCREEN_HALF_WIDTH = 160.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
// the time spans of the stamps
const s64 SECONDS_PER_DAY = 86400;
const s64 SECONDS_PER_HOUR = 3600;
const s32 SECONDS_PER_MINUTE = 60;
// the arguments of the number of the stamp (script::WordNumDigit::Func312CD4)
const u32 STAMP_DIGIT_ARG_1 = 10;
const u32 STAMP_DIGIT_ARG_3 = 4;
// the name word of the rows (script::Func56DE5C)
const s32 NAME_WORD_KIND = 4;
// the most messages of the history (CommonScrollBar)
const s32 HISTORY_MAX = 100;
} // namespace

// 0x009509E9
u8 BsMenuFriendChatLog::s_IsOpen;

// 0x0084B458
const BsMenuFriendChatLog::Info BsMenuFriendChatLog::s_StateInfos[5] = {
    {"In", &BsMenuFriendChatLog::Trans_In, &BsMenuFriendChatLog::State_In},
    {"Neutral", &BsMenuFriendChatLog::Trans_Neutral, &BsMenuFriendChatLog::State_Neutral},
    {"Out", &BsMenuFriendChatLog::Trans_Out, &BsMenuFriendChatLog::State_Out},
    {"MoveScroll", &BsMenuFriendChatLog::Trans_MoveScroll, &BsMenuFriendChatLog::State_MoveScroll},
    {"Idle", &BsMenuFriendChatLog::Trans_Idle, &BsMenuFriendChatLog::State_Idle},
};

// 0x007F183C
template oml::framework::Process* oml::framework::Process::Create<BsMenuFriendChatLog>();

// 0x002F18EC (name is ours)
void BsMenuFriendChatLog::SetupTexts()
{
    for (s32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "T_name", i);
        m_Rows[i].m_Name.SetTextBoxes(m_ListLayout.FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_village", i);
        m_Rows[i].m_Town.SetTextBoxes(m_ListLayout.FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_msg", i);
        m_Rows[i].m_Message.SetTextBoxes(m_ListLayout.FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_stamp", i);
        m_Rows[i].m_Time.SetTextBoxes(m_ListLayout.FindTextBox(g_FormatBuffer.getCString()), NULL);
    }
}

// 0x002F1A4C Idle
void BsMenuFriendChatLog::State_Idle()
{
    // empty (in the original too)
}

// 0x002F1A50 Idle
void BsMenuFriendChatLog::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002F1A54 (name is ours)
void BsMenuFriendChatLog::SetupScrollBar()
{
    // one step is the distance of two rows
    g_FormatBuffer.format("%s_%02d", "N_list", 0);
    f32 space = m_ListLayout.FindPane(g_FormatBuffer.getCString())->m_Translate.y;
    g_FormatBuffer.format("%s_%02d", "N_list", 1);
    space -= m_ListLayout.FindPane(g_FormatBuffer.getCString())->m_Translate.y;
    for (s32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "N_list", i);
        nw::lyt::Pane* pane = m_ListLayout.FindPane(g_FormatBuffer.getCString());
        m_ContentNodes[i].m_pPane = pane;
        m_ContentNodes[i].m_BasePosition = pane->m_Translate;
        m_ScrollBar.AddContent(&m_ContentNodes[i]);
    }
    const s32 num = netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.GetHistoryCount();
    m_PrevHistoryNum = num;
    m_HistoryNum = num;
    ScrollBarDescription desc = {ScrollBarSize::LARGE, 0.0f, ROW_NUM, 0, HISTORY_MAX, OnScrollCallback, NULL};
    desc.scrollSpace = space;
    desc.scrollSteps2 = m_HistoryNum;
    m_ScrollBar.Initialize(static_cast<ScrollBarDescription&&>(desc));
    m_ScrollBar.SetParent(m_BaseLayout.FindPane("N_scrl_pos_00"));
    m_ScrollBar.m_IsScrollByPad = true;
}

// 0x002F1C0C Neutral
void BsMenuFriendChatLog::State_Neutral()
{
    m_Button.Update();
    if (m_Button.m_Control.IsSelectOkDone()) {
        BsMenuMgr::s_Result = m_Button.m_Control.GetDecidedIndex();
        Change(&BsMenuFriendChatLog::State_Out);
        return;
    }
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    if (mgr->m_BestFriendMgr.m_HasNewMessage == true) {
        // a new message: the scroll stays on the same message
        s32 scroll = m_ScrollBar.m_Scroll;
        if (scroll == 0 || scroll == m_ScrollBar.m_MaxScroll) {
            scroll++;
        }
        const s32 num = mgr->m_BestFriendMgr.GetHistoryCount();
        m_HistoryNum = num;
        m_PrevHistoryNum = num;
        m_ScrollBar.SetItemNum(num, false);
        if (static_cast<u32>(m_HistoryNum) > ROW_NUM - 1) {
            m_ScrollBar.Scroll(scroll);
        }
    }
    m_ScrollBar.SetFrozen(m_Button.m_Control.IsSelectOkDone() || m_Button.m_Control.IsSelectOkOngoing());
    m_ScrollBar.Process();
    if (m_ScrollBar.m_IsPadModeEntered == true) {
        m_Button.m_Control.UnselectCurrent();
    }
    if (m_ScrollBar.m_IsDragging == true) {
        Change(&BsMenuFriendChatLog::State_MoveScroll);
    }
}

// 0x002F1D80 Neutral
void BsMenuFriendChatLog::Trans_Neutral()
{
    const s32 scroll = m_ScrollBar.m_Scroll;
    const s32 prev = m_PrevHistoryNum;
    const s32 num = netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.GetHistoryCount();
    m_HistoryNum = num;
    m_PrevHistoryNum = num;
    m_ScrollBar.SetItemNum(num, false);
    m_ScrollBar.Scroll(m_HistoryNum + scroll - prev);
    m_ScrollBar.SetFrozen(false);
}

// 0x002F1DFC In
void BsMenuFriendChatLog::State_In()
{
    if (!m_ListInAnim.IsDone() || !m_BaseInAnim.IsDone() || m_Button.m_Control.IsBusy()) {
        m_ListInAnim.IncreaseFrame();
        m_ListLayout.Animate();
        m_BaseInAnim.IncreaseFrame();
        m_BaseLayout.Animate();
        m_ScrollBar.Process();
        m_Button.Update();
        return;
    }
    m_ListLayout.UnbindAnimation(&m_ListInAnim, m_ListLayout.FindGroup("G_inout"), false);
    m_BaseLayout.UnbindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout"), false);
    Change(&BsMenuFriendChatLog::State_Neutral);
}

// 0x002F1EF8 In
void BsMenuFriendChatLog::Trans_In()
{
    m_ListLayout.BindAnimation(&m_ListInAnim, m_ListLayout.FindGroup("G_inout"), false);
    m_ListInAnim.SetFrame(0.0f);
    m_BaseLayout.BindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout"), false);
    m_BaseInAnim.SetFrame(0.0f);
    UpdateRows();
    m_ScrollBar.SetFrozen(true);
    m_Button.m_Control.StartIn();
}

// 0x002F1FB0 Out
void BsMenuFriendChatLog::State_Out()
{
    if (!m_ListOutAnim.IsDone() || !m_BaseOutAnim.IsDone() || m_Button.m_Control.IsBusy()) {
        m_ListOutAnim.IncreaseFrame();
        m_ListLayout.Animate();
        m_BaseOutAnim.IncreaseFrame();
        m_BaseLayout.Animate();
        m_ScrollBar.Process();
        m_Button.Update();
        return;
    }
    m_ListLayout.UnbindAnimation(&m_ListOutAnim, m_ListLayout.FindGroup("G_inout"), false);
    m_BaseLayout.UnbindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout"), false);
    netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.m_IsHistoryCut = false;
    StopSelf();
    Change(&BsMenuFriendChatLog::State_Idle);
}

// 0x002F20D8 Out
void BsMenuFriendChatLog::Trans_Out()
{
    m_ListLayout.BindAnimation(&m_ListOutAnim, m_ListLayout.FindGroup("G_inout"), false);
    m_ListOutAnim.SetFrame(0.0f);
    m_BaseLayout.BindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout"), false);
    m_BaseOutAnim.SetFrame(0.0f);
    m_ScrollBar.SetFrozen(true);
    m_Button.m_Control.StartOut();
}

// 0x002F2190 (name is ours)
void BsMenuFriendChatLog::OnScrollCallback(void* container)
{
    static_cast<BsMenuFriendChatLog*>(container)->UpdateRows();
}

// 0x002F2194 (name is ours)
void BsMenuFriendChatLog::UpdateRows()
{
    Message messages[ROW_NUM];
    const s32 num = netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.GetHistoryCount();
    const s32 start = m_ScrollBar.m_Scroll + (num - m_PrevHistoryNum);
    netgame::NetGameMgr::s_pInstance->GetBestFriendHistory(messages, ROW_NUM, start, &m_HistoryNum, true);
    for (u32 i = 0; i < ROW_NUM; i++) {
        if (i + start >= static_cast<u32>(m_HistoryNum)) {
            SetFlagVisible(m_ContentNodes[i].m_pPane, false);
            continue;
        }
        const Message& message = messages[i];
        {
            script::WordFix<9> name;
            Func56DE5C(&name, NAME_WORD_KIND);
            MakePlayerName(&name, message.player.playerName, message.player.gender & 1);
            m_Rows[i].m_Name.SetText(&name);
            m_Rows[i].m_Name.CommitText();
        }
        {
            script::WordFix<12> town;
            script::UiMgr::s_pInstance->Begin(NULL);
            {
                const script::WordCPtrSv townName(message.townName, 9);
                script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(townName, 0);
            }
            script::UiMgr::s_pInstance->ReadWord(&town, "SYS_2D_UI", SYS_2D_UI_FRIEND_LOG_TOWN, 0);
            script::UiMgr::s_pInstance->End();
            m_Rows[i].m_Town.SetText(&town);
            m_Rows[i].m_Town.CommitText();
        }
        {
            const script::WordCPtrSv text(message.text, 33);
            m_Rows[i].m_Message.SetText(&text);
            m_Rows[i].m_Message.CommitText();
        }
        SetTimeText(&message, i);
        SetFlagVisible(m_ContentNodes[i].m_pPane, true);
        // the frame of the row: an own notification
        m_ListLayout.BindAnimation(&m_ListKindAnim, m_pRowGroups[i], false);
        if (message.isNotification) {
            m_ListKindAnim.SetFrame(1.0f);
        } else {
            m_ListKindAnim.SetFrame(0.0f);
        }
        m_ListLayout.Animate();
        m_ListLayout.UnbindAnimation(&m_ListKindAnim, m_pRowGroups[i], false);
    }
}

// 0x002F2564 (name is ours)
void BsMenuFriendChatLog::SetTimeText(const Message* message, s32 row)
{
    const nn::fnd::DateTimeParameters now = *time::GetRealDate();
    const nn::fnd::DateTimeParameters sent = time::SvTimeToParameters(&message->time);
    const s64 seconds = time::GetDifferenceInSeconds(now, sent, true);
    script::WordFix<30> word;
    if (seconds >= SECONDS_PER_DAY) {
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_FRIEND_LOG_A_WHILE_AGO, 0);
        script::UiMgr::s_pInstance->End();
    } else if (seconds >= SECONDS_PER_HOUR) {
        const s32 hours = static_cast<s32>(seconds) / static_cast<s32>(SECONDS_PER_HOUR);
        script::WordNumDigit number;
        number.Func312CD4(hours, STAMP_DIGIT_ARG_1, 0, STAMP_DIGIT_ARG_3);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 0);
        script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_FRIEND_LOG_HOURS_AGO, 0);
        script::UiMgr::s_pInstance->End();
    } else {
        const s32 minutes = static_cast<s32>(seconds) / SECONDS_PER_MINUTE;
        script::WordNumDigit number;
        number.Func312CD4(minutes, STAMP_DIGIT_ARG_1, 0, STAMP_DIGIT_ARG_3);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 0);
        script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_FRIEND_LOG_MINUTES_AGO, 0);
        script::UiMgr::s_pInstance->End();
    }
    g_FormatBuffer.format("%s_%02d", "T_stamp", row);
    nw::lyt::TextBox* textBox = m_ListLayout.FindTextBox(g_FormatBuffer.getCString());
    if (textBox != NULL) {
        const f32 scale = script::Chip::CalcFitScale(textBox, &word);
        textBox->SetFontSize(nw::lyt::Size(textBox->m_FontSize.width * scale, textBox->m_FontSize.height));
    }
    m_Rows[row].m_Time.SetText(&word);
    m_Rows[row].m_Time.CommitText();
}

// 0x002F28D4 MoveScroll
void BsMenuFriendChatLog::State_MoveScroll()
{
    m_Button.Update();
    if (m_Button.m_Control.IsSelectOkDone()) {
        BsMenuMgr::s_Result = m_Button.m_Control.GetDecidedIndex();
        Change(&BsMenuFriendChatLog::State_Out);
        return;
    }
    m_ScrollBar.Process();
    if (!m_ScrollBar.m_IsDragging) {
        Change(&BsMenuFriendChatLog::State_Neutral);
    }
}

// 0x002F294C MoveScroll
void BsMenuFriendChatLog::Trans_MoveScroll()
{
    // empty (in the original too)
}

// 0x002F2950 slot 0x30
oml::framework::Result BsMenuFriendChatLog::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ListLayout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BaseLayout, true);
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F2990 slot 0x0C
oml::framework::Result BsMenuFriendChatLog::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Friend/friend.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Button.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_ListLayout.m_pArcReader = &m_Reader;
    m_ListLayout.Build("friend_log_cntnt.bclyt", NULL, LIST_CMD_CACHE_SIZE);
    m_ListInAnim.Initialize("friend_log_cntnt_in.bclan", &m_Reader);
    m_ListOutAnim.Initialize("friend_log_cntnt_out.bclan", &m_Reader);
    m_ListKindAnim.Initialize("friend_log_cntnt_kind.bclan", &m_Reader);
    m_BaseLayout.m_pArcReader = &m_Reader;
    m_BaseLayout.Build("friend_log.bclyt", NULL, BASE_CMD_CACHE_SIZE);
    m_BaseInAnim.Initialize("friend_log_in.bclan", &m_Reader);
    m_BaseOutAnim.Initialize("friend_log_out.bclan", &m_Reader);
    m_Button.Setup(BUTTON_POSITION);
    m_Button.m_Control.SetDecide(false);
    m_Button.m_Control.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    for (s32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "G_list", i);
        m_pRowGroups[i] = m_ListLayout.FindGroup(g_FormatBuffer.getCString());
    }
    // the rows are cut at the frame
    const nw::lyt::Pane* frame = m_ListLayout.FindPane("N_frame_pos_00");
    m_ListLayout.m_IsScissorEnable = true;
    m_ListLayout.m_ScissorX = SCREEN_HALF_WIDTH - (frame->m_Translate.x + frame->m_Size.width * 0.5f);
    m_ListLayout.m_ScissorY = frame->m_Translate.y - frame->m_Size.height * 0.5f + SCREEN_HALF_HEIGHT;
    m_ListLayout.m_ScissorWidth = frame->m_Size.width;
    m_ListLayout.m_ScissorHeight = frame->m_Size.height;
    SetupScrollBar();
    SetupTexts();
    Start("BsMenuFriendChatLog", s_StateInfos, 5);
    s_IsOpen = 1;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F2D24 slot 0x24
oml::framework::Result BsMenuFriendChatLog::Calc()
{
    Call();
    m_BaseLayout.Animate();
    m_ListLayout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F2DC8 slot 0x18
oml::framework::Result BsMenuFriendChatLog::Finalize()
{
    m_Reader.Clear();
    m_ListLayout.UnbindAllAnimation();
    m_BaseLayout.UnbindAllAnimation();
    m_ScrollBar.Finalize();
    m_Button.Finalize();
    s_IsOpen = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F2E1C
BsMenuFriendChatLog::BsMenuFriendChatLog() : m_ScrollBar(this), m_HistoryNum(0), m_PrevHistoryNum(0)
{
}

// 0x002F2F78 slot 0x00
// 0x002F2F68 (deleting dtor)
// 0x00777A08 (thunk)
// 0x007779F4 (deleting thunk)
BsMenuFriendChatLog::~BsMenuFriendChatLog()
{
    // (only the members are destroyed)
}
