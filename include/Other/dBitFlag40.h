#pragma once

#include "decomp.h"

// forty flags in five bytes (no RTTI; name is ours): bits outside of 0..39 are ignored (the functions are inline
// functions of the original whose copies lie in the shared code; AcNpc +0xB06)
struct BitFlag40
{
    static const u32 BIT_NUM = 40;

    DECOMP_NOINLINE void Set(u32 bit, bool on); // 0x00304068
    DECOMP_NOINLINE bool Test(u32 bit) const; // 0x00307CE0

    u8 m_Bits[5]; // 0x0
};
ASSERT_SIZE(BitFlag40, 0x5);
