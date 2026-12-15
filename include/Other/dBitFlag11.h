#pragma once

#include "decomp.h"

// eleven flags in two bytes (no RTTI; name is ours): bits outside of 0..10 are ignored (an inline function of the
// original whose copy lies in the shared code; PlayerState::flags)
struct BitFlag11
{
    static const u32 BIT_NUM = 11;

    BitFlag11()
    {
        m_Bits[0] = 0;
        m_Bits[1] = 0;
    }

    DECOMP_NOINLINE void Set(u32 bit, bool on); // 0x003169F4
    // (inline)
    bool Test(u32 bit) const { return (m_Bits[bit >> 3] >> (bit & 7)) & 1; }
    // (inline)
    void On(u32 bit) { m_Bits[bit >> 3] |= 1 << (bit & 7); }
    // (inline)
    void Clear(u32 bit) { m_Bits[bit >> 3] &= ~(1 << (bit & 7)); }

    u8 m_Bits[2]; // 0x0
};
ASSERT_SIZE(BitFlag11, 0x2);
