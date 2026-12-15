#pragma once

#include "decomp.h"

// fifty flags in seven bytes (no RTTI; name is ours): bits outside of 0..49 are ignored (inline functions of the
// original; AcPlayer +0x17D, one bit per mix of audio::bgm::TrackMixer)
struct BitFlag50
{
    static const u32 BIT_NUM = 50;

    BitFlag50() : m_Bits() {}

    // (inline)
    bool Test(u32 bit) const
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

    u8 m_Bits[7]; // 0x0
};
ASSERT_SIZE(BitFlag50, 0x7);
