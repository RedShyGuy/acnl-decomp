#include "Other/dBadgeExplainWindow.h"

#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_Picture.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "sead/seadFixedSafeString.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

// 0x002D6570 slot 0x28
void BadgeExplainWindow::Setup(const InitArg& arg)
{
    ExplainWindow::Setup(arg);
    m_pAll = m_Layout.FindPane("N_All");
    m_pBronze = m_Layout.FindPane("N_brnz_00");
    m_pSilver = m_Layout.FindPane("N_slvr_00");
    m_pGold = m_Layout.FindPane("N_gold_00");
    m_Title.SetTextBoxes(m_Layout.FindTextBox("T_bdg_00"), NULL);
    nw::lyt::TextBox* text = m_Layout.FindTextBox("T_msg_00");
    m_Text.SetTextBoxes(text, m_Layout.FindTextBox("RT_msg_00"), NULL, NULL);
}

// 0x002D6668 (name is ours)
void BadgeExplainWindow::SetBadge(u8 index, u8 level, s8 isMale, ssys::ma::lyt::ArcResAccReader* reader)
{
    if (level == LEVEL_BRONZE) {
        SetFlagVisible(m_pBronze, true);
        SetFlagVisible(m_pSilver, false);
        SetFlagVisible(m_pGold, false);
        SoundMgr::PlaySound(SE_SYS_BDG_VIEW_BRONZE, 0.0f);
    } else if (level == LEVEL_SILVER) {
        SetFlagVisible(m_pBronze, true);
        SetFlagVisible(m_pSilver, true);
        SetFlagVisible(m_pGold, false);
        SoundMgr::PlaySound(SE_SYS_BDG_VIEW_SILVER, 0.0f);
    } else if (level == LEVEL_GOLD) {
        SetFlagVisible(m_pBronze, true);
        SetFlagVisible(m_pSilver, true);
        SetFlagVisible(m_pGold, true);
        SoundMgr::PlaySound(SE_SYS_BDG_VIEW_GOLD, 0.0f);
    }
    u32 message = Func716CB8(&SvGetCurrentPlayer()->badges, index, level);
    if (message != 0) {
        message--;
    }
    script::WordFix<30> title;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&title, isMale ? "STR_BadgeM" : "STR_BadgeF", message, 0);
    script::UiMgr::s_pInstance->End();
    m_Title.SetText(&title);
    m_Title.CommitText();
    script::WordFix<111> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "STR_Badge_Explain", message, 0);
    script::UiMgr::s_pInstance->End();
    m_Text.SetText(&text);
    m_Text.CommitText();
    const char* pictures[3] = {"P_brnz_00", "P_slvr_00", "P_gold_00"};
    for (u32 i = 0; i < level; i++) {
        nw::lyt::Material* material = m_Layout.FindPicture(pictures[i])->GetMaterial(0);
        sead::FixedSafeString<32> name;
        g_FormatBuffer.format("%s_%02d", "bdg", index * 3 + i);
        name.format("%s.bclim", g_FormatBuffer.getCString());
        const nw::lyt::TextureInfo info =
            reader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(name.getCString());
        if (info.physicalAddress != 0) {
            material->GetTexMapAry()[0].Set(info);
            material->SetCacheDirty();
        }
    }
    m_Layout.Animate();
}

// 0x002D6B2C slot 0x18
bool BadgeExplainWindow::Finalize()
{
    const bool result = InOutWindow::Finalize();
    m_Text.Clear();
    m_Title.Clear();
    return result;
}

// 0x002D6B88 slot 0x00
// 0x002D6B54 (deleting dtor)
BadgeExplainWindow::~BadgeExplainWindow()
{
    // (only the members are destroyed)
}
