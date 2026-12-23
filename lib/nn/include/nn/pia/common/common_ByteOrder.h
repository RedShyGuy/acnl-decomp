#pragma once

#include "decomp.h"

namespace nn {
namespace pia {
namespace common {
class ByteOrder
{
public:
    // the bytes of a value in the reversed order, by swapping its halves (inline; the names are ours)
    static u32 Reverse32(u32 value)
    {
        value = ((value & 0xFF00FF00) >> 8) | ((value & 0x00FF00FF) << 8);
        return (value >> 16) | (value << 16);
    }
    static u64 Reverse64(u64 value)
    {
        value = ((value & 0xFF00FF00FF00FF00ull) >> 8) | ((value & 0x00FF00FF00FF00FFull) << 8);
        value = ((value & 0xFFFF0000FFFF0000ull) >> 16) | ((value & 0x0000FFFF0000FFFFull) << 16);
        return (value >> 32) | (value << 32);
    }

    static u64 Swap64(unsigned long long value); // 0x00429870 | fefates:bytes [tier B]
};
} // namespace common
} // namespace pia
} // namespace nn
