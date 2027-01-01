#pragma once

#include "decomp.h"

// ninety-six flags in twelve bytes (no RTTI; name is ours): bits outside of 0..95 are ignored (an inline function of the
// original whose copy lies in the shared code; AcPlayer +0x171)
struct BitFlag96
{
    static const u32 BIT_NUM = 96;

    BitFlag96() : m_Bits() {}

    void Set(u32 bit, bool on); // 0x00814E2C
    // (inline; the Thumb code calls its out-of-line copy)
    bool Test(u32 bit) const // 0x00316964
    {
        if (bit >= BIT_NUM) {
            return false;
        }
        return (m_Bits[bit >> 3] >> (bit & 7)) & 1;
    }
    // (inline)
    void On(u32 bit)
    {
        if (bit < BIT_NUM) {
            m_Bits[bit >> 3] |= 1 << (bit & 7);
        }
    }
    // (inline)
    void Clear(u32 bit)
    {
        if (bit < BIT_NUM) {
            m_Bits[bit >> 3] &= ~(1 << (bit & 7));
        }
    }

    u8 m_Bits[12]; // 0x0
};
ASSERT_SIZE(BitFlag96, 0xC);
