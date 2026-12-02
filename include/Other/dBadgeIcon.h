#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dLayout.h"

namespace nw {
namespace lyt {
class Pane;
class Picture;
} // namespace lyt
} // namespace nw

// A badge of the passport (bdg.bclyt, 24 in Passport): the picture of the badge in a ring of its level and a button.
// There is no RTTI; all names are ours.
class BadgeIcon
{
public:
    static const u8 INDEX_NONE = 24;

    BadgeIcon(); // 0x006CF15C
    ~BadgeIcon(); // 0x006CF1AC

    // the badge and its level (BadgeExplainWindow::Level): the ring of the level and the button
    void Setup(const u8* index, const u8* level); // 0x006CEF9C

    ::Layout m_Layout;                         // 0x000 bdg.bclyt
    nw::lyt::Pane* m_pRoot;                    // 0x14C N_All
    nw::lyt::Pane* m_pRing;                    // 0x150 P_ringG_00 (not used)
    nw::lyt::Pane* m_pBronzeRing;              // 0x154 P_ringB_00
    nw::lyt::Pane* m_pSilverRing;              // 0x158 P_ringS_00
    nw::lyt::Pane* m_pGoldRing;                // 0x15C P_ringG_00
    nw::lyt::Pane* m_pButton;                  // 0x160 B_bdg_00
    nw::lyt::Picture* m_pPicture;              // 0x164 P_bdg_00
    u8 m_Index;                                // 0x168 the badge (INDEX_NONE: none)
    u8 m_Level;                                // 0x169
    u8 _padding16A[2];                         // 0x16A
    ButtonActionNode m_Node;                   // 0x16C
    ButtonActionControl m_Control;             // 0x24C
};
ASSERT_OFFSET(BadgeIcon, m_pRoot, 0x14C);
ASSERT_OFFSET(BadgeIcon, m_Index, 0x168);
ASSERT_OFFSET(BadgeIcon, m_Node, 0x16C);
ASSERT_OFFSET(BadgeIcon, m_Control, 0x24C);
ASSERT_SIZE(BadgeIcon, 0x330);
