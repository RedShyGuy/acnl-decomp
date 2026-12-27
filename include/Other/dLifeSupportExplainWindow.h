#pragma once

#include "decomp.h"
#include "Other/dInOutAnimation.h"
#include "Other/dInOutWindow.h"
#include "script/dRenderGarden.h"
#include "script/dRenderRubySet.h"

namespace nw {
namespace lyt {
class Group;
} // namespace lyt
} // namespace nw

// The window of LifeSupportWindow that explains an initiative of the player: its title (STR_LifeSupport_Title), its text
// (STR_LifeSupport_Explain), its coupons (SvPlayerInitiative::GetCoupons, after "×"), the progress against the goal and the stamp of a
// completed initiative. Class name from the RTTI, all other names are ours.
// RTTI 24LifeSupportExplainWindow @ 0x008CD00C
// vtable 0x008F78A8 (vptr 0x008F78B0), offset_to_top 0, 13 entries
class LifeSupportExplainWindow : public ::InOutWindow
{
public:
    // (inline in LifeSupportWindow)
    LifeSupportExplainWindow()
        : m_pStampGroup(NULL), m_Title(94, 30), m_Coupons(50), m_Text(188, 60), m_Count(50), m_Index(0),
          m_IsNewStamp(false)
    {
    }
    // 0x0033E598 (deleting dtor)
    ~LifeSupportExplainWindow() {} // 0x0033E5E4 slot 0x00
    bool Finalize() // 0x0033E55C slot 0x18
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
    void Setup(const InitArg& arg); // 0x0033DDDC slot 0x28

    // the initiative at an index of the player (SvPlayerInitiative, as in ContentList)
    void SetInitiative(s32 index); // 0x0033E188

private:
    // the progress against the goal (shown when the initiative has one)
    void SetCount(u32 id, u32 progress); // 0x0033DFBC
    // the title of the initiative
    void SetTitle(u32 id); // 0x0033E0A4
    // the explanation of the initiative (with the goal and the name of the player)
    void SetText(u32 id); // 0x0033E29C
    // the coupons of the initiative
    void SetCoupons(u32 coupons); // 0x0033E430

public:
    ssys::ma::lyt::Animation m_StampAnim;      // 0x1B0 <name>_stamp
    nw::lyt::Group* m_pStampGroup;             // 0x1D8 G_stamp_00
    script::RenderRubySet m_Title;             // 0x1DC T_header_00 / RT_header_00
    script::RenderGarden m_Coupons;            // 0x2DC T_ticket_00
    script::RenderRubySet m_Text;              // 0x3A0 T_msg_00_W / RT_msg_00
    script::RenderGarden m_Count;              // 0x4A0 T_count_00
    InOutAnimation m_InOut;                    // 0x564
    s32 m_Index;                               // 0x5C0 the index of the initiative
    bool m_IsNewStamp;                         // 0x5C4 completed, but the stamp was not shown yet
};
ASSERT_OFFSET(LifeSupportExplainWindow, m_StampAnim, 0x1B0);
ASSERT_OFFSET(LifeSupportExplainWindow, m_pStampGroup, 0x1D8);
ASSERT_OFFSET(LifeSupportExplainWindow, m_Title, 0x1DC);
ASSERT_OFFSET(LifeSupportExplainWindow, m_Coupons, 0x2DC);
ASSERT_OFFSET(LifeSupportExplainWindow, m_Text, 0x3A0);
ASSERT_OFFSET(LifeSupportExplainWindow, m_Count, 0x4A0);
ASSERT_OFFSET(LifeSupportExplainWindow, m_InOut, 0x564);
ASSERT_OFFSET(LifeSupportExplainWindow, m_Index, 0x5C0);
ASSERT_SIZE(LifeSupportExplainWindow, 0x5C8);
