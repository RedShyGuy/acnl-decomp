#include "Bs/dBsMenuRandomHeadsUp.h"

#include "font/dMgr.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "time/time_Api.h"

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x5800;
// the frames of the first message and of the next ones
const s32 FIRST_MESSAGE_FRAMES = 150;
const s32 NEXT_MESSAGE_FRAMES = 300;
// the messages: the first one, then the others in turn at random distances
const u32 MESSAGE_NUM = 6;
const u32 OTHER_MESSAGE_NUM = 5;
// the day of the game begins at 6:00
const s32 DAY_START_HOURS = -6;
} // namespace

// 0x0095101C
BsMenuRandomHeadsUp* BsMenuRandomHeadsUp::s_pInstance;

// 0x00853A80
const BsMenuRandomHeadsUp::Info BsMenuRandomHeadsUp::s_StateInfos[4] = {
    {"最初のメッセージ", &BsMenuRandomHeadsUp::Trans_FirstMessage, &BsMenuRandomHeadsUp::State_FirstMessage},
    {"テキストアウト", &BsMenuRandomHeadsUp::Trans_TextOut, &BsMenuRandomHeadsUp::State_TextOut},
    {"テキストイン", &BsMenuRandomHeadsUp::Trans_TextIn, &BsMenuRandomHeadsUp::State_TextIn},
    {"次のメッセージ", &BsMenuRandomHeadsUp::Trans_NextMessage, &BsMenuRandomHeadsUp::State_NextMessage},
};

// 0x007F1884
template oml::framework::Process* oml::framework::Process::Create<BsMenuRandomHeadsUp>();

// 0x002F30F4 (name is ours)
void BsMenuRandomHeadsUp::UpdateTexts()
{
    script::WordFix<128> title;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&title, "SYS_2D_Rndmatch_Title", m_Index, 0);
    script::UiMgr::s_pInstance->End();
    m_Title.SetText(&title);
    m_Title.CommitText();
    script::WordFix<450> message;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&message, "SYS_2D_Rndmatch", m_Index, 0);
    script::UiMgr::s_pInstance->End();
    m_Message.SetText(&message);
    m_Message.CommitText();
}

// 0x002F32C8 (name from the table)
void BsMenuRandomHeadsUp::State_TextIn()
{
    if (!m_InAnim.IsDone()) {
        m_InAnim.IncreaseFrame();
        return;
    }
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
    Change(&BsMenuRandomHeadsUp::State_NextMessage);
}

// 0x002F3334 (name from the table)
void BsMenuRandomHeadsUp::Trans_TextIn()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_InAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
}

// 0x002F3380 (name from the table)
void BsMenuRandomHeadsUp::State_TextOut()
{
    if (!m_OutAnim.IsDone()) {
        m_OutAnim.IncreaseFrame();
        return;
    }
    // the next message is another one at random
    const u32 range = m_Index == 0 ? OTHER_MESSAGE_NUM : OTHER_MESSAGE_NUM - 1;
    m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_Index = m_Random.getU32(range) + 1 + m_Index;
    if (m_Index >= MESSAGE_NUM) {
        m_Index -= OTHER_MESSAGE_NUM;
    }
    UpdateTexts();
    Change(&BsMenuRandomHeadsUp::State_TextIn);
}

// 0x002F3434 (name from the table)
void BsMenuRandomHeadsUp::Trans_TextOut()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_OutAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
}

// 0x002F3480 (name from the table)
void BsMenuRandomHeadsUp::State_NextMessage()
{
    if (--m_Timer > 0) {
        return;
    }
    Change(&BsMenuRandomHeadsUp::State_TextOut);
}

// 0x002F34B0 (name from the table)
void BsMenuRandomHeadsUp::Trans_NextMessage()
{
    m_Timer = NEXT_MESSAGE_FRAMES;
}

// 0x002F34BC (name from the table)
void BsMenuRandomHeadsUp::State_FirstMessage()
{
    if (--m_Timer > 0) {
        return;
    }
    Change(&BsMenuRandomHeadsUp::State_TextOut);
}

// 0x002F34EC (name from the table)
void BsMenuRandomHeadsUp::Trans_FirstMessage()
{
    m_Timer = FIRST_MESSAGE_FRAMES;
}

// 0x002F34F8 (name after the RTTI)
oml::framework::Result BsMenuRandomHeadsUp::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F3518 (name after the RTTI)
oml::framework::Result BsMenuRandomHeadsUp::Initialize()
{
    if (!m_Reader.ReadArc("Layout/warning/warning.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    m_Layout.m_pArcReader = &m_Reader;
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                   fonts->GetFont(font::GARDEN_RUBY));
    m_Layout.Build("warning_00.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = 0;
    m_OutAnim.Initialize("warning_00_text_out.bclan", &m_Reader);
    m_InAnim.Initialize("warning_00_text_in.bclan", &m_Reader);
    m_Title.SetTextBoxes(m_Layout.FindTextBox("T_header_00"), NULL, NULL, NULL);
    m_Message.SetTextBoxes(m_Layout.FindTextBox("T_msg_00_W"), NULL, NULL, NULL);
    m_Index = 0;
    UpdateTexts();
    // the random numbers of the day of the game
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    Func312848(&date, 0, DAY_START_HOURS, 0, 0);
    m_Random.init((date.year << 9) + (date.month << 5) + (date.day << 8) + (date.hour << 16) + (date.minute << 8));
    Start("BsMenuRandomHeadsUp", s_StateInfos, 4);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F37DC (name after the RTTI)
oml::framework::Result BsMenuRandomHeadsUp::Calc()
{
    Call();
    m_Layout.ssys::ma::lyt::Layout::Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F3878 (name after the RTTI)
oml::framework::Result BsMenuRandomHeadsUp::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_Title.Clear();
    m_Message.Clear();
    m_Reader.Clear();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

BsMenuRandomHeadsUp::BsMenuRandomHeadsUp() : m_Title(128, 64), m_Message(450, 120)
{
    m_Random.init(0);
    m_Timer = 0;
    m_Index = 0;
}

// 0x002F3914 (name after the RTTI)
// 0x002F38C0 (deleting dtor)
// 0x0077584C (thunk)
// 0x007757F8 (deleting thunk)
BsMenuRandomHeadsUp::~BsMenuRandomHeadsUp()
{
    // (only the members are destroyed)
}
