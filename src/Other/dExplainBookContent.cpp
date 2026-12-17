#include "Other/dExplainBookContent.h"

#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "g3d/g3d_System.h"
#include "Item/item_Api.h"
#include "nw/lyt/lyt_TextBox.h"
#include "script/dChip.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dUiPhrase.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the command cache size and the layer of the layout
const u32 CMD_CACHE_SIZE = 0x3000;
const u8 LAYOUT_LAYER = 134;
// the frame of the pattern of the upper screen when the explanation goes out (BsMenuBg::StartChange)
const u8 BG_EXPLAIN_OUT_FRAMES = 3;

// (inline) the font of a text box becomes narrower until the text fits
DECOMP_ALWAYS_INLINE void FitTextBox(nw::lyt::TextBox* textBox, const script::IWord* word)
{
    if (textBox != NULL) {
        const f32 scale = script::Chip::CalcFitScale(textBox, word);
        textBox->SetFontSize(nw::lyt::Size(textBox->m_FontSize.width * scale, textBox->m_FontSize.height));
    }
}
} // namespace

// 0x008494B0
const ExplainBookContent::Info ExplainBookContent::s_StateInfos[6] = {
    {"Idle", &ExplainBookContent::Trans_Idle, &ExplainBookContent::State_Idle},
    {"In", &ExplainBookContent::Trans_In, &ExplainBookContent::State_In},
    {"Neutral", &ExplainBookContent::Trans_Neutral, &ExplainBookContent::State_Neutral},
    {"Out", &ExplainBookContent::Trans_Out, &ExplainBookContent::State_Out},
    {"FadeIn", &ExplainBookContent::Trans_FadeIn, &ExplainBookContent::State_FadeIn},
    {"FadeOut", &ExplainBookContent::Trans_FadeOut, &ExplainBookContent::State_FadeOut},
};

// 0x002E1EA0 Idle
void ExplainBookContent::State_Idle()
{
    // empty (in the original too)
}

// 0x002E1EA4 Idle
void ExplainBookContent::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002E1EA8 (name is ours)
void ExplainBookContent::SetTimeText(s32 index)
{
    script::WordFix<20> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_Referencebook", index - 1, 0);
    script::UiMgr::s_pInstance->End();
    m_TimeText.SetText(&word);
    m_TimeText.CommitText();
    FitTextBox(m_Layout.FindTextBox("T_hbtnt_01"), &word);
}

// 0x002E1FCC (name is ours)
void ExplainBookContent::SetSeasonText(s32 index)
{
    script::WordFix<30> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_Referencebook", index - 1, 0);
    script::UiMgr::s_pInstance->End();
    m_SeasonText.SetText(&word);
    m_SeasonText.CommitText();
    FitTextBox(m_Layout.FindTextBox("T_season_01"), &word);
}

// 0x002E2170 (name is ours)
void ExplainBookContent::SetSizeInchText(u32 size)
{
    script::WordFix<15> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_19(size, 0);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_SIZE_INCH, 0);
    script::UiMgr::s_pInstance->End();
    m_SizeText.SetText(&word);
    m_SizeText.CommitText();
}

// 0x002E2270 (name is ours)
void ExplainBookContent::SetSizeMmText(u32 size)
{
    script::WordFix<15> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_20(size, 0);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_SIZE_MM, 0);
    script::UiMgr::s_pInstance->End();
    m_SizeText.SetText(&word);
    m_SizeText.CommitText();
}

// 0x002E2370 (name is ours)
void ExplainBookContent::UpdateTexts()
{
    if (m_Item.IsEmpty()) {
        return;
    }
    SetNameText();
    s32 season = 0;
    s32 value = 0;
    if (m_Item.GetKind() == item::KIND_INSECT) {
        {
            script::WordFix<20> word;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_TIME, 0);
            script::UiMgr::s_pInstance->End();
            m_TimeLabel.SetText(&word);
            m_TimeLabel.CommitText();
        }
        GetInsectBookTexts(&season, &value, &m_Item);
        SetSeasonText(season);
        SetTimeText(value);
        SetSizeMmText(GetCaughtInsectSize(&m_Item));
    } else if (m_Item.GetKind() == item::KIND_FISH) {
        {
            script::WordFix<20> word;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_LOCATION, 0);
            script::UiMgr::s_pInstance->End();
            m_TimeLabel.SetText(&word);
            m_TimeLabel.CommitText();
        }
        Func616908(&season, &value, &m_Item);
        SetSeasonText(season);
        SetTimeText(value);
        SetSizeInchText(Func616A08(&m_Item));
    } else if (m_Item.GetKind() == item::KIND_DIVE_FISH) {
        {
            script::WordFix<20> word;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_TIME, 0);
            script::UiMgr::s_pInstance->End();
            m_TimeLabel.SetText(&word);
            m_TimeLabel.CommitText();
        }
        Func616AD4(&season, &value, &m_Item);
        SetSeasonText(season);
        SetTimeText(value);
        SetSizeInchText(Func617144(&m_Item));
    }
}

// 0x002E25F0 FadeIn
void ExplainBookContent::State_FadeIn()
{
    if (m_FadeInAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_FadeInAnim, m_Layout.FindGroup("G_fade_00"), false);
        Change(&ExplainBookContent::State_Neutral);
        return;
    }
    m_FadeInAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x002E2664 FadeIn
void ExplainBookContent::Trans_FadeIn()
{
    UpdateTexts();
    m_Layout.BindAnimation(&m_FadeInAnim, m_Layout.FindGroup("G_fade_00"), false);
    m_FadeInAnim.SetFrame(0.0f);
}

// 0x002E26B4 FadeOut
void ExplainBookContent::State_FadeOut()
{
    if (m_FadeOutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_FadeOutAnim, m_Layout.FindGroup("G_fade_00"), false);
        Change(&ExplainBookContent::State_FadeIn);
        return;
    }
    m_FadeOutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x002E2728 Neutral
void ExplainBookContent::State_Neutral()
{
    if (!m_Item.IsEmpty() && m_IsShown) {
        Func6D9C44(&m_Item);
    }
}

// 0x002E2764 FadeOut
void ExplainBookContent::Trans_FadeOut()
{
    m_Layout.BindAnimation(&m_FadeOutAnim, m_Layout.FindGroup("G_fade_00"), false);
    m_FadeOutAnim.SetFrame(0.0f);
}

// 0x002E27B0 Neutral
void ExplainBookContent::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x002E27B4 (name is ours)
void ExplainBookContent::SetNameText()
{
    script::WordFix<21> word;
    {
        const script::WordFix<33> name = m_Item.GetName(NULL);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2C0(name, 0);
        script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_NAME, 0);
        script::UiMgr::s_pInstance->End();
        m_NameText.SetText(&word);
        m_NameText.CommitText();
    }
}

// 0x002E28EC In
void ExplainBookContent::State_In()
{
    if (m_InAnim.IsDone() && BsMenuMgr::Get()->m_pBsMenuBg->IsChangeDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
        g3d::BeginRender();
        Change(&ExplainBookContent::State_Neutral);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x002E2978 In
void ExplainBookContent::Trans_In()
{
    m_IsShown = true;
    UpdateTexts();
    // the frame of the kind
    m_Layout.BindAnimation(&m_KindAnim, m_Layout.FindGroup("G_kind_00"), false);
    if (m_Item.GetKind() == item::KIND_INSECT) {
        m_KindAnim.SetFrame(0.0f);
    } else if (m_Item.GetKind() == item::KIND_FISH) {
        m_KindAnim.SetFrame(1.0f);
    } else if (m_Item.GetKind() == item::KIND_DIVE_FISH) {
        m_KindAnim.SetFrame(2.0f);
    }
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, m_Layout.FindGroup("G_kind_00"), false);
    BsMenuMgr::Get()->m_pBsMenuBg->StartChange(BsMenuBg::TOP_KIND_SHOWN, BsMenuBg::TOP_FRAMES_MENU);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x002E2AD8 Out
void ExplainBookContent::State_Out()
{
    if (m_IsShown) {
        if (!m_OutAnim.IsDone() || !BsMenuMgr::Get()->m_pBsMenuBg->IsChangeDone()) {
            m_OutAnim.IncreaseFrame();
            m_Layout.Animate();
            return;
        }
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
        m_IsShown = false;
    }
    Change(&ExplainBookContent::State_Idle);
}

// 0x002E2B78 Out
void ExplainBookContent::Trans_Out()
{
    if (m_IsShown) {
        m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
        m_OutAnim.SetFrame(0.0f);
        m_Layout.Animate();
        BsMenuMgr::Get()->m_pBsMenuBg->StartChange(BsMenuBg::TOP_KIND_HIDDEN, BG_EXPLAIN_OUT_FRAMES);
        g3d::EndRender();
    }
}

// 0x002E2BF4 (name is ours)
void ExplainBookContent::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_Layout.m_pArcReader = reader;
    m_Layout.Build("m_book_T.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_InAnim.Initialize("m_book_T_in.bclan", reader);
    m_OutAnim.Initialize("m_book_T_out.bclan", reader);
    m_FadeInAnim.Initialize("m_book_T_fade_in.bclan", reader);
    m_FadeOutAnim.Initialize("m_book_T_fade_out.bclan", reader);
    m_KindAnim.Initialize("m_book_T_kind.bclan", reader);
    m_IsShown = false;
    m_NameText.SetTextBoxes(m_Layout.FindTextBox("T_itm_00"), NULL);
    m_SeasonText.SetTextBoxes(m_Layout.FindTextBox("T_season_01"), NULL);
    m_TimeText.SetTextBoxes(m_Layout.FindTextBox("T_hbtnt_01"), NULL);
    m_SizeText.SetTextBoxes(m_Layout.FindTextBox("T_size_01"), NULL);
    m_SeasonLabel.SetTextBoxes(m_Layout.FindTextBox("T_season_00"), NULL);
    m_TimeLabel.SetTextBoxes(m_Layout.FindTextBox("T_hbtnt_00"), NULL);
    m_SizeLabel.SetTextBoxes(m_Layout.FindTextBox("T_size_00"), NULL);
    {
        script::WordFix<20> word;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_SEASON, 0);
        script::UiMgr::s_pInstance->End();
        m_SeasonLabel.SetText(&word);
        m_SeasonLabel.CommitText();
    }
    {
        script::WordFix<20> word;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_BOOK_RECORD_SIZE, 0);
        script::UiMgr::s_pInstance->End();
        m_SizeLabel.SetText(&word);
        m_SizeLabel.CommitText();
    }
    Start("ExplainBookContent", s_StateInfos, 6);
}

// 0x002E2F40
ExplainBookContent::ExplainBookContent()
    : m_SeasonLabel(20), m_TimeLabel(20), m_SizeLabel(20), m_NameText(21), m_SeasonText(30), m_TimeText(20),
      m_SizeText(15), m_Item(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY)), m_IsShown(false)
{
}

// 0x002E30A4 slot 0x00
// 0x002E301C (deleting dtor)
ExplainBookContent::~ExplainBookContent()
{
    // (only the members are destroyed)
}
