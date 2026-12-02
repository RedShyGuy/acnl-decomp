#include "Other/dVisitedPlayerData.h"

#include "nw/lyt/lyt_TextBox.h"
#include "script/dChip.h"
#include "script/dPhrase.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"

namespace {
// (inline) the width of the text box is scaled so that the word fits
DECOMP_ALWAYS_INLINE void FitTextWidth(nw::lyt::TextBox* textBox, const script::IWord* word)
{
    const f32 scale = script::Chip::CalcFitScale(textBox, word);
    const nw::lyt::Size& size = textBox->GetFontSize();
    textBox->SetFontSize(nw::lyt::Size(size.width * scale, size.height));
}
} // namespace

// 0x002D58C4 (name is ours)
void VisitedPlayerData::SetTown(const script::IWord* town)
{
    script::WordFix<14> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(*town, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_VISITED_PLAYER_TOWN, 0);
    script::UiMgr::s_pInstance->End();
    FitTextWidth(m_Town.m_pTextBox, &text);
    m_Town.SetText(&text);
    m_Town.CommitText();
}

// 0x002D5A38 (name is ours)
void VisitedPlayerData::SetOnOff(bool isOn)
{
    script::WordFix<8> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", isOn ? SYS_2D_UI_ON : SYS_2D_UI_OFF, 0);
    script::UiMgr::s_pInstance->End();
    m_OnOff.SetText(&text);
    m_OnOff.CommitText();
}

// 0x002D5B34 (name is ours)
void VisitedPlayerData::SetName(const script::IWord* name)
{
    script::WordFix<14> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(*name, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_VISITED_PLAYER_NAME, 0);
    script::UiMgr::s_pInstance->End();
    FitTextWidth(m_Name.m_pTextBox, &text);
    m_Name.SetText(&text);
    m_Name.CommitText();
}

// 0x002D5CA8 (name after the RTTI)
VisitedPlayerData::VisitedPlayerData() : m_Name(14), m_Town(14), m_OnOff(8)
{
}

// 0x002D5D10 slot 0x00
// 0x002D5CE0 (deleting dtor)
VisitedPlayerData::~VisitedPlayerData()
{
    // (only the members are destroyed)
}
