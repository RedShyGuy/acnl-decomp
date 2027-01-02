#pragma once

#include <string.h>

#include "decomp.h"

// N flags in bytes (no RTTI; template and names are ours): bits from N on are ignored, Test gives false for them. The
// members are inline functions of the original; the copies of some of them lie in the shared code (src/Other/dBitFlag.cpp).
// SmallBitArray (Other/dSmallBitArray.h) is the same with a signed index.
template <u32 N>
struct BitFlag
{
    static const u32 BIT_NUM = N;

    // eight of the flags
    struct Byte
    {
        void On(u32 bit) { m_Value |= 1 << bit; }
        void Clear(u32 bit) { m_Value &= ~(1 << bit); }

        u8 m_Value;
    };

    BitFlag() { Fill(false); }

    // all bits (also the unused ones of the last byte)
    void Fill(bool isSet)
    {
        if (isSet) {
            memset(m_Bits, 0xFF, sizeof(m_Bits));
        } else {
            memset(m_Bits, 0, sizeof(m_Bits));
        }
    }
    bool Test(u32 bit) const;
    void On(u32 bit);
    void Clear(u32 bit);
    void Set(u32 bit, bool on);
    // the number of the bits with the value
    u32 Count(bool value) const
    {
        u32 count = 0;
        for (u32 bit = 0; bit < N; bit++) {
            if (Test(bit) == value) {
                count++;
            }
        }
        return count;
    }

    // (inline) a flag of a byte
    void OnInByte(const u32& index, u32 bit) { m_Bits[index].On(bit); }
    void ClearInByte(const u32& index, u32 bit) { m_Bits[index].Clear(bit); }

    Byte m_Bits[(N + 7) / 8];
};

template <u32 N>
bool BitFlag<N>::Test(u32 bit) const
{
    if (bit >= N) {
        return false;
    }
    return (m_Bits[bit >> 3].m_Value >> (bit & 7)) & 1;
}

template <u32 N>
void BitFlag<N>::On(u32 bit)
{
    if (bit < N) {
        OnInByte(bit >> 3, bit & 7);
    }
}

template <u32 N>
void BitFlag<N>::Clear(u32 bit)
{
    if (bit < N) {
        ClearInByte(bit >> 3, bit & 7);
    }
}

template <u32 N>
void BitFlag<N>::Set(u32 bit, bool on)
{
    if (on) {
        On(bit);
    } else {
        Clear(bit);
    }
}
