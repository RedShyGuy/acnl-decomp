#pragma once

#include "decomp.h"

// nineteen flags in three bytes (no RTTI; name is ours): bits outside of 0..18 are ignored (an inline function of the
// original whose copy lies in the shared code; NpcTalkRecept +0x224)
struct BitFlag19
{
    static const u32 BIT_NUM = 19;

    BitFlag19()
    {
        m_Bits[0] = 0;
        m_Bits[1] = 0;
        m_Bits[2] = 0;
    }

    DECOMP_NOINLINE void Set(u32 bit, bool on); // 0x00814C30
    // (inline)
    bool Test(u32 bit) const { return (m_Bits[bit >> 3] >> (bit & 7)) & 1; }

    u8 m_Bits[3]; // 0x0
};
ASSERT_SIZE(BitFlag19, 0x3);
