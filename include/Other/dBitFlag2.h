#pragma once

#include "decomp.h"

// two flags in a byte (no RTTI; name is ours): bits outside of 0..1 are ignored (the original embeds the
// functions; PlayerWork)
struct BitFlag2
{
    static const u32 BIT_NUM = 2;

    BitFlag2() : m_Bits(0) {}

    // (inline) false for bits outside
    bool Test(u32 bit) const { return bit < BIT_NUM && (((&m_Bits)[bit >> 3] >> (bit & 7)) & 1) != 0; }
    // (inline)
    void On(u32 bit)
    {
        if (bit < BIT_NUM) {
            (&m_Bits)[bit >> 3] |= static_cast<u8>(1 << (bit & 7));
        }
    }
    // (inline)
    void Clear(u32 bit)
    {
        if (bit < BIT_NUM) {
            (&m_Bits)[bit >> 3] &= static_cast<u8>(~(1 << (bit & 7)));
        }
    }

    u8 m_Bits; // 0x0
};
ASSERT_SIZE(BitFlag2, 0x1);
