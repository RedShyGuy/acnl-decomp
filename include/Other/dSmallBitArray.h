#pragma once

#include "decomp.h"

#include <string.h>

// A small array of N bits (template and names are ours): an index from N on does nothing, Get gives false for it.
// ARMCC inlines the members into ARM code; Thumb code calls the ARM copies of each N (the template area
// 0x00814E7C..0x00815018 and 0x0082A608.., Set of 28 and 18 at 0x00301504/0x00301B84, see the explicit instantiations
// in src/Other/dHelpers30.cpp).
template <s32 N>
struct SmallBitArray {
    // (no bits are written: the owner sets them, NpcNetShareInfo with SetAll in its constructor)
    SmallBitArray() {}
    explicit SmallBitArray(bool isSet);

    void SetAll(bool isSet);
    void On(s32 index);
    void Off(s32 index);
    void Set(s32 index, bool isSet);
    bool Get(s32 index) const;

    u8 bits[(N + 7) / 8];
};

template <s32 N>
SmallBitArray<N>::SmallBitArray(bool isSet)
{
    SetAll(isSet);
}

template <s32 N>
void SmallBitArray<N>::SetAll(bool isSet)
{
    if (isSet) {
        memset(bits, 0xFF, sizeof(bits));
    } else {
        memset(bits, 0, sizeof(bits));
    }
}

template <s32 N>
void SmallBitArray<N>::On(s32 index)
{
    if (static_cast<u32>(index) < static_cast<u32>(N)) {
        bits[index / 8] |= 1 << (index & 7);
    }
}

template <s32 N>
void SmallBitArray<N>::Off(s32 index)
{
    if (static_cast<u32>(index) < static_cast<u32>(N)) {
        bits[index / 8] &= ~(1 << (index & 7));
    }
}

template <s32 N>
void SmallBitArray<N>::Set(s32 index, bool isSet)
{
    u8* byte = &bits[index / 8];
    const u32 mask = 1u << (index & 7);
    if (isSet) {
        if (static_cast<u32>(index) < static_cast<u32>(N)) {
            *byte |= mask;
        }
    } else {
        if (static_cast<u32>(index) < static_cast<u32>(N)) {
            *byte &= ~mask;
        }
    }
}

template <s32 N>
bool SmallBitArray<N>::Get(s32 index) const
{
    if (static_cast<u32>(index) >= static_cast<u32>(N)) {
        return false;
    }
    return (bits[index / 8] >> (index & 7)) & 1;
}
