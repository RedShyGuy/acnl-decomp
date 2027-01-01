#pragma once

#include "decomp.h"

// three flags in a byte (no RTTI; name is ours): bits outside of 0..2 are ignored (the original embeds the functions)
struct BitFlag3
{
    static const u32 BIT_NUM = 3;

    BitFlag3() : m_Bits(0) {}

    // (inline)
    void On(u32 bit)
    {
        if (bit < BIT_NUM) {
            (&m_Bits)[bit >> 3] |= 1 << (bit & 7);
        }
    }
    // (inline; without a range check)
    void Clear(u32 bit) { (&m_Bits)[bit >> 3] &= static_cast<u8>(~(1 << (bit & 7))); }
    // (inline) the number of the bits with the value (name is ours)
    u32 Count(bool value) const
    {
        u32 count = 0;
        for (u32 bit = 0; bit < BIT_NUM; bit++) {
            if (bit < BIT_NUM && ((((&m_Bits)[bit >> 3] >> (bit & 7)) & 1) != 0) == value) {
                count++;
            }
        }
        return count;
    }
    // (inline) false for bits outside
    bool Test(u32 bit) const
    {
        if (bit >= BIT_NUM) {
            return false;
        }
        return ((&m_Bits)[bit >> 3] >> (bit & 7)) & 1;
    }

    u8 m_Bits; // 0x0
};
ASSERT_SIZE(BitFlag3, 0x1);
