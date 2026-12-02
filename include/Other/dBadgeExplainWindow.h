#pragma once

#include "decomp.h"
#include "Other/dExplainWindow.h"
#include "Other/dInOutAnimation.h"
#include "script/dRenderGarden.h"
#include "script/dRenderRubySet.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The window that explains a badge of the passport: its name (STR_BadgeM / STR_BadgeF), its text (STR_Badge_Explain) and
// the pictures of the levels reached (bronze, silver, gold). Class name from the RTTI, all other names are ours.
// RTTI 18BadgeExplainWindow @ 0x008CC710
// vtable 0x008F3E5C (vptr 0x008F3E64), offset_to_top 0, 13 entries
class BadgeExplainWindow : public ::ExplainWindow
{
public:
    // the levels of a badge
    enum Level : u8
    {
        LEVEL_NONE = 0,
        LEVEL_BRONZE = 1,
        LEVEL_SILVER = 2,
        LEVEL_GOLD = 3,
    };

    // (inline in Passport)
    BadgeExplainWindow() : m_pAll(NULL), m_pBronze(NULL), m_pSilver(NULL), m_pGold(NULL), m_Title(30), m_Text(111, 10) {}
    // 0x002D6B54 (deleting dtor)
    ~BadgeExplainWindow() override; // 0x002D6B88 slot 0x00
    bool Finalize() override; // 0x002D6B2C slot 0x18
    void Setup(const InitArg& arg) override; // 0x002D6570 slot 0x28

    // the badge index at a level (the pictures from reader; isMale: the name in STR_BadgeM)
    void SetBadge(u8 index, u8 level, s8 isMale, ssys::ma::lyt::ArcResAccReader* reader); // 0x002D6668

    nw::lyt::Pane* m_pAll;                     // 0x204 N_All
    nw::lyt::Pane* m_pBronze;                  // 0x208 N_brnz_00
    nw::lyt::Pane* m_pSilver;                  // 0x20C N_slvr_00
    nw::lyt::Pane* m_pGold;                    // 0x210 N_gold_00
    script::RenderGarden m_Title;              // 0x214 T_bdg_00
    script::RenderRubySet m_Text;              // 0x2D8 T_msg_00 / RT_msg_00
    InOutAnimation m_InOut;                    // 0x3D8 (Passport)
};
ASSERT_OFFSET(BadgeExplainWindow, m_pAll, 0x204);
ASSERT_OFFSET(BadgeExplainWindow, m_Title, 0x214);
ASSERT_OFFSET(BadgeExplainWindow, m_Text, 0x2D8);
ASSERT_OFFSET(BadgeExplainWindow, m_InOut, 0x3D8);
ASSERT_SIZE(BadgeExplainWindow, 0x434);
