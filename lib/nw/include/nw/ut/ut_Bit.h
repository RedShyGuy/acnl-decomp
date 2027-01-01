#pragma once

#include "decomp.h"

namespace nw {
namespace ut {
// Bits of a flag field (inline, names are ours). The mask is made in the type of the field, so ARMCC clears the bits
// of a byte field with `and #imm8` (the layout code of the original clears its pane and material flags this way,
// never with `bic`); setting a bit first clears it and then ors in the value, also for a constant value.
template <typename T>
inline void SetBit(T* bits, int pos, bool value)
{
    const T mask = T(~(1 << pos));
    *bits &= mask;
    *bits |= (value ? 1 : 0) << pos;
}

// the bit is set (the mask in the type of the field: ARMCC tests it with `ands`)
template <typename T>
inline bool TestBit(T bits, int pos)
{
    const T mask = T(1 << pos);
    return (bits & mask) != 0;
}

// a field of width bits at pos is set to value
template <typename T>
inline void SetBits(T* bits, int pos, int width, int value)
{
    const T mask = T(~(((1 << width) - 1) << pos));
    *bits &= mask;
    *bits |= value << pos;
}

// the bits of mask are cleared
template <typename T>
inline void ClearBits(T* bits, int mask)
{
    const T keep = T(~mask);
    *bits &= keep;
}
} // namespace ut
} // namespace nw
