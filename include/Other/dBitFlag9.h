#pragma once

#include "decomp.h"

// nine flags in two bytes (no RTTI; name is ours): bits outside of 0..8 are ignored by Clear (an inline function of the
// original; its copy in the shared code is called by the Thumb code, AcPlayer::EndFinalize; g_PlayerWork.unkFlags)
struct BitFlag9
{
    static const u32 BIT_NUM = 9;

    BitFlag9() : m_Bits() {}

    // (inline)
    bool Test(u32 bit) const { return (m_Bits[bit >> 3] >> (bit & 7)) & 1; }
    // (inline) sets a bit without the range test
    void On(u32 bit) { m_Bits[bit >> 3] |= static_cast<u8>(1 << (bit & 7)); }
    // (inline; the Thumb code calls its out-of-line copy)
    void Clear(u32 bit) // 0x00814D8C
    {
        if (bit < BIT_NUM) {
            m_Bits[bit >> 3] &= static_cast<u8>(~(1 << (bit & 7)));
        }
    }

    u8 m_Bits[2]; // 0x0
};
ASSERT_SIZE(BitFlag9, 0x2);
