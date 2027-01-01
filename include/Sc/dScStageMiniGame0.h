#pragma once

#include "decomp.h"
#include "Bs/dBsScene.h"
#include "Utl/dUtlBase.h"

// The scene of the first mini game stage (names are ours except the class): like ScStage it makes the heaps of the
// stage, loads the scene resources and builds the stage, without the parts of the town.
// RTTI 16ScStageMiniGame0 @ 0x008CC3A4
// vtable 0x008F2D20 (vptr 0x008F2D28), offset_to_top 0, 23 entries
class ScStageMiniGame0 : public ::UtlBase<BsScene>
{
public:
    // (inline in its factory Process::Create<ScStageMiniGame0> 0x007F03F0)
    ScStageMiniGame0() : m_IsNextApplied(false) { m_Unknown18 = m_Unknown17 = 0; }
    virtual ~ScStageMiniGame0(); // 0x00313AF0 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002BCBDC slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Calc(); // 0x002BCB98 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002BCB90 slot 0x30 | slot vf_0x30 of oml::framework::Process
    oml::framework::Result vf_0x40(); // 0x0071DF7C slot 0x40 | virtual slot, introduced by BsScene
    bool StartInitialize(); // 0x002BC990 slot 0x44
    oml::framework::Result UpdateInitialize(); // 0x002BC948 slot 0x48
    bool EndInitialize(); // 0x002BC8A4 slot 0x4C
    bool StartFinalize(); // 0x002BCB68 slot 0x50
    oml::framework::Result UpdateFinalize(); // 0x002BCB50 slot 0x54
    bool EndFinalize(); // 0x002BCAB4 slot 0x58

    // (names are ours; no caller in code.bin) the children and the mini game mix of the music: resumed when the scene
    // is paused, paused when it is not (true when it changed)
    bool ResumeMiniGame(); // 0x002BCA84
    bool PauseMiniGame(); // 0x002BCB24

    // the scene while it is initialized (StartInitialize to StartFinalize; name is ours)
    static ScStageMiniGame0* s_pInstance;

    bool m_IsNextApplied; // 0x16 stage::ApplyNext was called
    u8 m_Unknown17;       // 0x17 (only the constructor sets it in code.bin)
    bool m_Unknown18;     // 0x18 (only the constructor sets it in code.bin)
};
ASSERT_OFFSET(ScStageMiniGame0, m_IsNextApplied, 0x16);
ASSERT_SIZE(ScStageMiniGame0, 0x1C);
