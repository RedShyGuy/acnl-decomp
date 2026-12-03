#include "Other/dLifeSupportExplainWindow.h"

#include "nw/lyt/lyt_Pane.h"
#include "Other/dAtmWindow.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dPhrase.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "sead/seadSafeStringBase.h"
#include "sead/seadWFixedSafeString.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"

namespace {
// the bit of SvPlayerInitiative::initiativeFlags of an initiative: the stamp was shown (as in ContentList)
const u8 INITIATIVE_STAMP_SHOWN = 1 << 1;
// the format of the numbers (WordNumDigit)
const u32 NUMBER_BASE = 10;
const u32 NUMBER_DIGITS = 10;
const u32 NUMBER_KIND = 4;
// the length of the progress text
const u32 COUNT_LENGTH = 50;
} // namespace

// 0x0033DDDC slot 0x28
void LifeSupportExplainWindow::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    ::Layout* layout = &m_Layout;
    g_FormatBuffer.format("%s_%s.bclan", arg.name, "stamp");
    m_StampAnim.Initialize(g_FormatBuffer.getCString(), arg.reader);
    g_FormatBuffer.format("%s_%02d_W", "T_msg", 0);
    nw::lyt::TextBox* text = layout->FindTextBox(g_FormatBuffer.getCString());
    g_FormatBuffer.format("%s_%02d", "RT_msg", 0);
    m_Text.SetTextBoxes(text, layout->FindTextBox(g_FormatBuffer.getCString()), NULL, NULL);
    m_Coupons.SetTextBoxes(layout->FindTextBox("T_ticket_00"), NULL);
    nw::lyt::TextBox* title = layout->FindTextBox("T_header_00");
    m_Title.SetTextBoxes(title, layout->FindTextBox("RT_header_00"), NULL, NULL);
    m_Count.SetTextBoxes(layout->FindTextBox("T_count_00"), NULL);
    m_pStampGroup = layout->FindGroup("G_stamp_00");
    ResetToOut();
    m_InOut.Initialize(reinterpret_cast<const InOutAnimation::Description&>(arg), &m_Layout);
}

// 0x0033DFBC (name is ours)
void LifeSupportExplainWindow::SetCount(u32 id, u32 progress)
{
    const u32* info = Func29BE48(static_cast<u8>(id));
    nw::lyt::Pane* pane = m_Layout.FindPane("N_count_00");
    bool isShown = true;
    if (info[2] == 0) {
        isShown = false;
    } else {
        sead::WFixedSafeString<COUNT_LENGTH> count;
        count.format(L"%d/%d", progress, info[3]);
        const script::WordCPtr word(reinterpret_cast<const char16*>(count.getCString()), COUNT_LENGTH);
        m_Count.SetText(&word);
        m_Count.CommitText();
    }
    if (pane != NULL) {
        SetFlagVisible(pane, isShown);
    }
}

// 0x0033E0A4 (name is ours)
void LifeSupportExplainWindow::SetTitle(u32 id)
{
    script::WordFix<94> title;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&title, "STR_LifeSupport_Title", static_cast<u8>(id - 1), 0);
    script::UiMgr::s_pInstance->End();
    m_Title.SetText(&title);
    m_Title.CommitText();
}

// 0x0033E188 (name is ours)
void LifeSupportExplainWindow::SetInitiative(s32 index)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    const SvPlayerInitiative* initiative = &player->initiative;
    m_Index = index;
    const u32 id = Func716500(initiative, index);
    SetTitle(id);
    SetCoupons(Func7166D8(initiative, id));
    SetText(id);
    SetCount(id, initiative->initiativeProgress[id]);
    bool isCompleted = Func7167E8(initiative, id);
    if (isCompleted && !(initiative->initiativeFlags[id] & INITIATIVE_STAMP_SHOWN)) {
        m_IsNewStamp = true;
        isCompleted = false;
    } else {
        m_IsNewStamp = false;
    }
    ssys::ma::lyt::Animation* stamp = &m_StampAnim;
    m_Layout.BindAnimation(stamp, m_pStampGroup, false);
    stamp->SetFrame(isCompleted ? stamp->m_FrameCount - 1.0f : 0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(stamp, m_pStampGroup, false);
    m_Layout.Animate();
}

// 0x0033E29C (name is ours)
void LifeSupportExplainWindow::SetText(u32 id)
{
    const u32* info = Func29BE48(static_cast<u8>(id));
    script::WordNumDigit goal;
    goal.Func312CD4(info[3], NUMBER_BASE, NUMBER_DIGITS, NUMBER_KIND);
    const SvPlayer* player = SvGetCurrentPlayer();
    script::WordFix<188> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(goal, 0);
    if (player != NULL) {
        const script::WordFix<33> name = player->townFruit.item.GetName(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2C0(name, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&text, "STR_LifeSupport_Explain", static_cast<u8>(id - 1), 0);
    script::UiMgr::s_pInstance->End();
    m_Text.SetText(&text);
    m_Text.CommitText();
}

// 0x0033E430 (name is ours)
void LifeSupportExplainWindow::SetCoupons(u32 coupons)
{
    script::WordFix<50> text;
    script::WordNumDigit number;
    number.Func312CD4(coupons, NUMBER_BASE, NUMBER_DIGITS, NUMBER_KIND);
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_COUPON_TIMES, 0);
    script::UiMgr::s_pInstance->End();
    static_cast<script::IWord&>(text).Append(number);
    m_Coupons.SetText(&text);
    m_Coupons.CommitText();
}

// 0x0033E55C slot 0x18
bool LifeSupportExplainWindow::Finalize()
{
    if (!InOutWindow::Finalize()) {
        return false;
    }
    m_Title.Clear();
    m_Coupons.Clear();
    m_Text.Clear();
    m_Count.Clear();
    return true;
}

// 0x0033E5E4 slot 0x00
// 0x0033E598 (deleting dtor)
LifeSupportExplainWindow::~LifeSupportExplainWindow()
{
    // (only the members are destroyed)
}
