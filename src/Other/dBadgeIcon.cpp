#include "Other/dBadgeIcon.h"

#include "Other/dBadgeExplainWindow.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"

namespace {
// the offset of the hand cursor from the button
const f32 CURSOR_OFFSET_Y = -60.0f;
} // namespace

// 0x006CEF9C (name is ours)
void BadgeIcon::Setup(const u8* index, const u8* level)
{
    m_Index = *index;
    m_Level = *level;
    nw::lyt::Group* group = NULL;
    if (m_Level == BadgeExplainWindow::LEVEL_BRONZE) {
        SetFlagVisible(m_pGoldRing, false);
        SetFlagVisible(m_pSilverRing, false);
        SetFlagVisible(m_pBronzeRing, true);
        group = m_Layout.FindGroup("G_bdgB_00");
    } else if (m_Level == BadgeExplainWindow::LEVEL_SILVER) {
        SetFlagVisible(m_pGoldRing, false);
        SetFlagVisible(m_pSilverRing, true);
        SetFlagVisible(m_pBronzeRing, false);
        group = m_Layout.FindGroup("G_bdgS_00");
    } else if (m_Level == BadgeExplainWindow::LEVEL_GOLD) {
        SetFlagVisible(m_pGoldRing, true);
        SetFlagVisible(m_pSilverRing, false);
        SetFlagVisible(m_pBronzeRing, false);
        group = m_Layout.FindGroup("G_bdgG_00");
    }
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    info.pane = m_pButton;
    info.group = group;
    m_Node.m_SeOk = SE_SYS_BDG_ICON_SELECTED;
    m_Node.m_OkSoundEnabled = true;
    m_Node.m_Se = SE_SYS_BDG_ICON_ACTIVE;
    m_Node.m_SoundEnabled = true;
    m_Node.m_SoundMode = true;
    m_Node.Initialize(info);
}

// 0x006CF15C (name is ours)
BadgeIcon::BadgeIcon()
    : m_pRoot(NULL), m_pRing(NULL), m_pBronzeRing(NULL), m_pSilverRing(NULL), m_pGoldRing(NULL), m_pButton(NULL),
      m_pPicture(NULL), m_Index(INDEX_NONE), m_Level(4)
{
}

// 0x006CF1AC (name is ours)
BadgeIcon::~BadgeIcon()
{
    // (only the members are destroyed)
}
