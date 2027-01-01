#pragma once

#include "decomp.h"
#include "Bs/dBsScene.h"
#include "Utl/dUtlBase.h"

// The scene of the second mini game stage (names are ours except the class), like ScStageMiniGame0.
// RTTI 16ScStageMiniGame1 @ 0x008CC3B0
// vtable 0x008F2D84 (vptr 0x008F2D8C), offset_to_top 0, 23 entries
class ScStageMiniGame1 : public ::UtlBase<BsScene>
{
public:
    // (inline in its factory Process::Create<ScStageMiniGame1> 0x007F042C)
    ScStageMiniGame1() : m_IsNextApplied(false), m_Unknown17(false)
    {
        // (no code: always false here, but it decides the order of the stores in the factory)
        m_Unknown17 = m_IsNextApplied;
        m_IsNextApplied = false;
    }
    virtual ~ScStageMiniGame1(); // 0x002BCEB0 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002BCEA0 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Calc(); // 0x002BCE5C slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002BCE54 slot 0x30 | slot vf_0x30 of oml::framework::Process
    oml::framework::Result vf_0x40(); // 0x0071DF84 slot 0x40 | virtual slot, introduced by BsScene
    bool StartInitialize(); // 0x002BCCC8 slot 0x44
    oml::framework::Result UpdateInitialize(); // 0x002BCC80 slot 0x48
    bool EndInitialize(); // 0x002BCBEC slot 0x4C
    bool StartFinalize(); // 0x002BCE3C slot 0x50
    oml::framework::Result UpdateFinalize(); // 0x002BCE24 slot 0x54
    bool EndFinalize(); // 0x002BCDB4 slot 0x58

    u8 m_IsNextApplied;   // 0x16 stage::ApplyNext was called
    bool m_Unknown17;     // 0x17 (only the constructor sets it in code.bin)
    u32 m_Unknown18;      // 0x18 (not set by the constructor)
};
ASSERT_OFFSET(ScStageMiniGame1, m_IsNextApplied, 0x16);
ASSERT_SIZE(ScStageMiniGame1, 0x1C);
