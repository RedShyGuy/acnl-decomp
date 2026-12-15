#pragma once

#include "decomp.h"

// ten flags in two bytes (no RTTI; name is ours): On ignores bits outside of 0..9 (inline only; the design slots of
// PlayerTakeOffDesigns)
struct BitFlag10
{
    static const u32 BIT_NUM = 10;

    BitFlag10()
    {
        m_Bits[0] = 0;
        m_Bits[1] = 0;
    }

    bool Test(u32 bit) const { return (m_Bits[bit >> 3] >> (bit & 7)) & 1; }
    void On(u32 bit)
    {
        if (bit < BIT_NUM) {
            m_Bits[bit >> 3] |= 1 << (bit & 7);
        }
    }

    u8 m_Bits[2]; // 0x0
};
ASSERT_SIZE(BitFlag10, 0x2);
