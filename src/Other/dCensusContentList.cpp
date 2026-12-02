#include "Other/dCensusContentList.h"

#include "event/dEventBase.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Other/dRegion.h"
#include "script/dChip.h"
#include "script/dPhrase.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvPlayer.h"

namespace {
// the rows the list shows at once and the kind of the scroll bar
const s32 SCROLL_VISIBLE_ROWS = 6;
// the format of the numbers (WordNumDigit)
const u32 NUMBER_BASE = 10;
const u32 NUMBER_DIGITS = 10;
const u32 NUMBER_KIND = 4;
// the half size of the lower screen (the scissor rectangle)
const f32 SCREEN_HALF_WIDTH = 160.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
} // namespace

// (inline) the width of a text box is scaled so that the word fits
static inline void FitTextWidth(nw::lyt::TextBox* textBox, const script::IWord* word)
{
    const f32 scale = script::Chip::CalcFitScale(textBox, word);
    const nw::lyt::Size& size = textBox->GetFontSize();
    textBox->SetFontSize(nw::lyt::Size(size.width * scale, size.height));
}

// 0x002CB438 (name is ours)
void CensusContentList::SetScissor(const nw::lyt::Pane* frame)
{
    ::Layout* layout = &m_Layout;
    const nn::math::VEC2 size(frame->m_Size.width, frame->m_Size.height);
    layout->m_IsScissorEnable = true;
    layout->m_ScissorX = SCREEN_HALF_WIDTH - (frame->m_GlbMtx.m[0][3] + size.x * 0.5f);
    layout->m_ScissorY = frame->m_GlbMtx.m[1][3] - size.y * 0.5f + SCREEN_HALF_HEIGHT;
    layout->m_ScissorWidth = size.x;
    layout->m_ScissorHeight = size.y;
}

// 0x002CB494 (name is ours)
CensusContentList::Row::Row() : m_Title(64), m_Value(32), m_ValueFontSize(0.0f, 0.0f), m_TitleFontSize(0.0f, 0.0f)
{
}

// 0x002CB4CC (name is ours)
CensusContentList::Row::~Row()
{
    // (only the members are destroyed)
}

// 0x002CB4E4 slot 0x28
void CensusContentList::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    g_FormatBuffer.format("%s_%s.bclan", arg.name, "kind");
    m_KindAnim.Initialize(g_FormatBuffer.getCString(), arg.reader);
    ::Layout* layout = &m_Layout;
    for (u32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "G_list", i);
        m_RowGroups[i] = layout->FindGroup(g_FormatBuffer.getCString());
    }
    m_pListAll = m_Layout.FindPane("N_listall_00");
    m_pHeader = m_Layout.FindPane("N_header_00");
    m_HeaderText.SetTextBoxes(layout->FindTextBox("T_header_00"), NULL);
    for (u32 i = 0; i < ROW_NUM; i++) {
        Row* row = &m_Rows[i];
        g_FormatBuffer.format("%s_%02d", "T_list", i);
        nw::lyt::TextBox* title = layout->FindTextBox(g_FormatBuffer.getCString());
        row->m_Title.SetTextBoxes(title, NULL);
        row->m_TitleFontSize = title->GetFontSize();
        g_FormatBuffer.format("%s_%02d", "T_count", i);
        nw::lyt::TextBox* value = layout->FindTextBox(g_FormatBuffer.getCString());
        row->m_Value.SetTextBoxes(value, NULL);
        row->m_ValueFontSize = value->GetFontSize();
    }
    SetHeaderText();
    SetupScroll();
    m_InOut.Initialize(reinterpret_cast<const InOutAnimation::Description&>(arg), &m_Layout);
}

// 0x002CB71C (name is ours)
void CensusContentList::SetHeaderText()
{
    script::WordFix<64> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_CENSUS_HEADER, 0);
    script::UiMgr::s_pInstance->End();
    m_HeaderText.SetText(&text);
    m_HeaderText.CommitText();
}

// 0x002CB804 (name is ours)
void CensusContentList::SetupScroll()
{
    CommonScrollBar* scrollBar = &m_ScrollBar;
    for (u32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "N_list", i);
        nw::lyt::Pane* pane = m_Layout.FindPane(g_FormatBuffer.getCString());
        ContentNode* node = &m_Nodes[i];
        node->m_pPane = pane;
        node->m_BasePosition = pane->m_Translate;
        scrollBar->AddContent(node);
    }
    const f32 space = m_Nodes[0].m_pPane->m_Translate.y - m_Nodes[1].m_pPane->m_Translate.y;
    if (m_ListOffset == 0.0f) {
        m_ListOffset = m_pListAll->m_Translate.y - space;
    }
    if (m_ListTop == 0.0f) {
        m_ListTop = m_pHeader->m_Translate.y;
    }
    m_ValueNum = 0;
    for (u32 i = 0; i < CENSUS_VALUE_NUM; i++) {
        if (IsCensusValueShown(GetCensusValueOfRow(i))) {
            m_ValueNum++;
        }
    }
    ScrollBarDescription desc = {ScrollBarSize::SMALL, 0.0f, SCROLL_VISIBLE_ROWS, 0, 0, &CensusContentList::OnScroll, NULL};
    desc.scrollSpace = space;
    desc.scrollSteps2 = m_ValueNum;
    desc.unk0 = m_ValueNum;
    scrollBar->Initialize(static_cast<ScrollBarDescription&&>(desc));
    m_ScrollBar.m_IsScrollByPad = true;
    scrollBar->Scroll(g_CensusSetting.scroll);
}

// 0x002CB9E8 (name is ours)
void CensusContentList::SetRow(s32 index, s32 row)
{
    u32 value = 0;
    s32 count = -1;
    for (u32 i = 0; count < index; i++) {
        value = GetCensusValueOfRow(i);
        if (IsCensusValueShown(value)) {
            count++;
        }
    }
    if (count >= m_ValueNum) {
        return;
    }
    const u32 unit = GetCensusUnitIndex(value);
    if (unit >= 9) {
        return;
    }
    const SvPlayer* player = SvGetCurrentPlayer();
    script::WordFix<64> title;
    script::UiMgr::s_pInstance->Begin(NULL);
    if (player != NULL) {
        const script::WordFix<33> name = player->unk_0xA47A.item.GetName(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2C0(name, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&title, "STR_Kokusei_Title", GetCensusTitleIndex(value), 0);
    script::UiMgr::s_pInstance->End();
    Row* rowData = &m_Rows[row];
    nw::lyt::TextBox* titleBox = rowData->m_Title.m_pTextBox;
    titleBox->SetFontSize(rowData->m_TitleFontSize);
    FitTextWidth(titleBox, &title);
    rowData->m_Title.SetText(&title);
    rowData->m_Title.CommitText();
    script::WordFix<32> text;
    script::WordNumDigit number;
    const s32 amount = GetCensusValueForSlot(value, SvGetCurrentTownSlot());
    if (unit != 0) {
        number.Func312CD4(amount, NUMBER_BASE, NUMBER_DIGITS, NUMBER_KIND);
    } else {
        const s32 region = GetRegion();
        if (region == event::REGION_JAPAN || region == event::REGION_KOREA) {
            number.Func312CD4(amount, NUMBER_BASE, 1, NUMBER_KIND);
        } else {
            number.Func5E3D70(amount, NUMBER_BASE);
        }
    }
    static_cast<script::IWord&>(text).Copy(number);
    nw::lyt::TextBox* valueBox = rowData->m_Value.m_pTextBox;
    valueBox->SetFontSize(rowData->m_ValueFontSize);
    FitTextWidth(valueBox, &text);
    rowData->m_Value.SetText(&text);
    rowData->m_Value.CommitText();
}

// 0x002CBEB0 (name is ours)
void CensusContentList::UpdateHeader()
{
    if (m_ScrollBar.m_Scroll != 0) {
        SetFlagVisible(m_pHeader, false);
        return;
    }
    SetFlagVisible(m_pHeader, true);
    const f32 y = m_ScrollBar.m_ScrollRemainder + static_cast<f32>(m_ScrollBar.m_Scroll) * m_ScrollBar.m_ScrollSpace;
    const nn::math::VEC3 position(m_pHeader->m_Translate.x, m_ListTop + y, m_pHeader->m_Translate.z);
    m_pHeader->SetTranslate(position);
}

// 0x002CBF44 (name is ours)
void CensusContentList::OnScroll(void* container)
{
    static_cast<CensusContentList*>(container)->UpdateRows();
}

// 0x002CBF48 (name is ours)
void CensusContentList::UpdateRows()
{
    const s32 scroll = m_ScrollBar.m_Scroll;
    SetFlagVisible(m_Nodes[0].m_pPane, scroll != 0);
    SetFlagVisible(m_Nodes[ROW_NUM - 1].m_pPane, m_ScrollBar.m_Scroll != m_ScrollBar.m_MaxScroll);
    for (s32 i = 0; i < ROW_NUM; i++) {
        if (m_Nodes[i].m_pPane->IsVisible()) {
            SetRow(scroll + i - 1, i);
        }
    }
    UpdateHeader();
    m_Layout.Animate();
}

// 0x002CC014 slot 0x18
bool CensusContentList::Finalize()
{
    if (!InOutWindow::Finalize()) {
        return false;
    }
    m_ScrollBar.Finalize();
    for (u32 i = 0; i < ROW_NUM; i++) {
        m_Rows[i].m_Title.Clear();
        m_Rows[i].m_Value.Clear();
    }
    m_HeaderText.Clear();
    g_CensusSetting.scroll = m_ScrollBar.m_Scroll;
    return true;
}

// 0x002CC0A4 slot 0x00
// 0x002CC094 (deleting dtor)
CensusContentList::~CensusContentList()
{
    // (only the members are destroyed)
}
