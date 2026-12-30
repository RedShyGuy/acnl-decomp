#pragma once

#include "decomp.h"

// seven flags in a byte (no RTTI; name is ours): bits outside of 0..6 are ignored (an inline function of the original
// whose copy lies in the shared code next to BitFlag11::Set; PlayerState::flags2)
struct BitFlag7
{
    static const u32 BIT_NUM = 7;

    BitFlag7() : m_Bits(0) {}

    void Set(u32 bit, bool on); // 0x003169A4
    // (inline) false for bits outside; the Thumb code calls its out-of-line copy
    bool Test(u32 bit) const { return bit < BIT_NUM && (((&m_Bits)[bit >> 3] >> (bit & 7)) & 1) != 0; } // 0x00316984
    // (inline) sets a bit without the range test (AcPlayer::UpdateHammerSwing)
    void On(u32 bit) { (&m_Bits)[bit >> 3] |= static_cast<u8>(1 << (bit & 7)); }
    // (inline)
    void Clear(u32 bit) { (&m_Bits)[bit >> 3] &= static_cast<u8>(~(1 << (bit & 7))); }

    u8 m_Bits; // 0x0
};
ASSERT_SIZE(BitFlag7, 0x1);
