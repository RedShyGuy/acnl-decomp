#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"

namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The background of the date/time menu BsMenuSetupTime (clk_BG.bclyt of Layout/ClockSet/clock.arc): a looping
// animation with an in and an out animation of the group G_inout_00. Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 13SetDateTimeBg @ 0x008CBAB0
// vtable 0x008EF780 (vptr 0x008EF788), offset_to_top 0, 3 entries
class SetDateTimeBg : public ::state::Mode<SetDateTimeBg>
{
public:
    // (inline in the constructor of BsMenuSetupTime)
    SetDateTimeBg() {}
    // 0x00244F50 (deleting dtor)
    ~SetDateTimeBg() {} // 0x00244F88

    void Initialize(ssys::ma::lyt::ArcResAccReader* reader); // 0x00244E3C
    // (inline in the owner) the background comes in / goes out
    void StartIn() { Change(&SetDateTimeBg::State_In); }
    void StartOut() { Change(&SetDateTimeBg::State_Out); }

    // the states (names from the table)
    void State_Idle(); // 0x00244C6C
    void Trans_Idle(); // 0x00244C70
    void State_In(); // 0x00244C94
    void Trans_In(); // 0x00244D08
    void State_Neutral(); // 0x00244C74
    void Trans_Neutral(); // 0x00244C90
    void State_Out(); // 0x00244D74
    void Trans_Out(); // 0x00244DE8

    static const Info s_StateInfos[4]; // 0x008542C0

    ::Layout m_Layout;                          // 0x024 clk_BG
    ssys::ma::lyt::Animation m_InAnim;          // 0x170 clk_BG_in
    ssys::ma::lyt::Animation m_LoopAnim;        // 0x198 clk_BG_loop (G_loop_00)
    ssys::ma::lyt::Animation m_OutAnim;         // 0x1C0 clk_BG_out
};
ASSERT_OFFSET(SetDateTimeBg, m_Layout, 0x24);
ASSERT_OFFSET(SetDateTimeBg, m_InAnim, 0x170);
ASSERT_OFFSET(SetDateTimeBg, m_OutAnim, 0x1C0);
ASSERT_SIZE(SetDateTimeBg, 0x1E8);
