#pragma once

#include <string.h>

#include "decomp.h"

// eleven flags in two bytes (no RTTI; name is ours): bits outside of 0..10 are ignored (an inline function of the
// original whose copy lies in the shared code; PlayerState::flags)
struct BitFlag11
{
    static const u32 BIT_NUM = 11;

    // (the two bytes cleared as one halfword: InitPlayerState 0x00186A78)
    BitFlag11() { memset(m_Bits, 0, sizeof(m_Bits)); }

    void Set(u32 bit, bool on); // 0x003169F4
    // (inline)
    bool Test(u32 bit) const { return (m_Bits[bit >> 3] >> (bit & 7)) & 1; }
    // (inline)
    void On(u32 bit) { m_Bits[bit >> 3] |= 1 << (bit & 7); }
    // (inline)
    void Clear(u32 bit) { m_Bits[bit >> 3] &= ~(1 << (bit & 7)); }

    u8 m_Bits[2]; // 0x0
};
ASSERT_SIZE(BitFlag11, 0x2);
