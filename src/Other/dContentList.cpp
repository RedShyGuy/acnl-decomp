#include "Other/dContentList.h"

#include "nw/lyt/lyt_Pane.h"
#include "Other/dAtmWindow.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"

extern const nn::math::VEC2 VEC2_ZERO;

namespace {
// the initiatives (SvInitiative::Name; 0: none)
const u32 INITIATIVE_NUM = 102;
// the bit of SvPlayerInitiative::initiativeFlags of an initiative: the stamp was shown
const u8 INITIATIVE_STAMP_SHOWN = 1 << 1;
} // namespace

// 0x001C7F84 slot 0x28
void ContentList::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    g_FormatBuffer.format("%s_%s.bclan", arg.name, "stamp");
    m_StampAnim.Initialize(g_FormatBuffer.getCString(), arg.reader);
    ::Layout* layout = &m_Layout;
    for (u32 i = 0; i < ITEM_NUM; i++) {
        Item* item = &m_Items[i];
        g_FormatBuffer.format("%s_%02d", "T_header", i);
        item->m_Title.SetTextBoxes(layout->FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_limit", i);
        item->m_Limit.SetTextBoxes(layout->FindTextBox(g_FormatBuffer.getCString()), NULL);
    }
    for (u32 i = 0; i < ITEM_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "N_btn", i);
        m_ButtonPanes[i] = layout->FindPane(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", "G_stamp", i);
        m_StampGroups[i] = layout->FindGroup(g_FormatBuffer.getCString());
    }
    m_pCursor = layout->FindPane("N_slct_00");
    nw::lyt::Pane* parent = m_pCursor->m_pParent;
    if (parent != NULL) {
        parent->RemoveChild(m_pCursor);
    }
    m_pCursor->SetTranslate(nn::math::VEC3(VEC2_ZERO.x, VEC2_ZERO.y, 0.0f));
    m_InOut.Initialize(reinterpret_cast<const InOutAnimation::Description&>(arg), &m_Layout);
}

// 0x001C81B8 slot 0x40
void ContentList::SetupButtons()
{
    for (u32 i = 0; i < ITEM_NUM; i++) {
        m_Buttons[i].m_SeOk = SE_SYS_LIFE_SUP_ITEM_SELECTED;
        m_Buttons[i].m_OkSoundEnabled = true;
        m_Buttons[i].m_Se = SE_SYS_LIFE_SUP_ITEM_ACTIVE;
        m_Buttons[i].m_SoundEnabled = true;
        m_Buttons[i].m_SoundMode = true;
    }
}

// 0x001C821C (name is ours)
void ContentList::SetupItems()
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    const SvPlayerInitiative* initiative = &player->initiative;
    s32 row = 0;
    for (u32 i = 0; i < ITEM_NUM; i++) {
        m_Buttons[i].m_IsActive = false;
        SetFlagVisible(m_ButtonPanes[i], false);
        const u32 id = Func716500(initiative, i);
        if (id == 0 || id >= INITIATIVE_NUM) {
            continue;
        }
        bool isCompleted = Func7167E8(initiative, id);
        if (isCompleted && !(initiative->initiativeFlags[id] & INITIATIVE_STAMP_SHOWN)) {
            m_IsNewStamp[row] = true;
            isCompleted = false;
        } else {
            m_IsNewStamp[row] = false;
        }
        if (row < ITEM_NUM) {
            ssys::ma::lyt::Animation* stamp = &m_StampAnim;
            m_Layout.BindAnimation(stamp, m_StampGroups[row], false);
            stamp->SetFrame(isCompleted ? stamp->m_FrameCount - 1.0f : 0.0f);
            m_Layout.Animate();
            m_Layout.UnbindAnimation(stamp, m_StampGroups[row], false);
        }
        script::WordFix<64> title;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&title, "STR_LifeSupport_Title", static_cast<u8>(id - 1), 0);
        script::UiMgr::s_pInstance->End();
        m_Items[row].m_Title.SetText(&title);
        m_Items[row].m_Title.CommitText();
        s32 limit;
        switch (Func29BE48(id)[1]) {
        case 0:
            limit = 2;
            break;
        case 1:
            limit = 1;
            break;
        case 2:
        case 3:
            limit = 0;
            break;
        default:
            limit = -1;
            break;
        }
        if (limit >= 0) {
            script::WordFix<32> text;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->ReadWord(&text, "STR_LifeSupport_Limit", static_cast<u8>(limit), 0);
            script::UiMgr::s_pInstance->End();
            m_Items[row].m_Limit.SetText(&text);
            m_Items[row].m_Limit.CommitText();
        }
        m_Buttons[row].m_IsActive = true;
        SetFlagVisible(m_ButtonPanes[row], true);
        row++;
    }
    m_Layout.Animate();
}

// 0x001C85F4 slot 0x18
bool ContentList::Finalize()
{
    if (!InOutWindowInButton<4>::Finalize()) {
        return false;
    }
    if (m_pCursor->m_pParent == NULL) {
        m_ButtonPanes[0]->AppendChild(m_pCursor);
    }
    for (u32 i = 0; i < ITEM_NUM; i++) {
        m_Items[i].m_Title.Clear();
        m_Items[i].m_Limit.Clear();
    }
    return true;
}

// 0x001C86EC slot 0x00
// 0x001C8670 (deleting dtor)
ContentList::~ContentList()
{
    // (only the members are destroyed)
}
