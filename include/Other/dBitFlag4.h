#pragma once

#include "decomp.h"

// four flags in a byte (no RTTI; name is ours): bits outside of 0..3 are ignored (the original embeds On/Clear in
// PlayerWork; Set has a copy in the shared code, called by ObjTalkRecept)
struct BitFlag4
{
    static const u32 BIT_NUM = 4;

    BitFlag4() : m_Bits(0) {}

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

    DECOMP_NOINLINE void Set(u32 bit, bool on); // 0x00814C80

    u8 m_Bits; // 0x0
};
ASSERT_SIZE(BitFlag4, 0x1);
