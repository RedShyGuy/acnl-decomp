#pragma once

#include "types.h"

// Byte order conversion (names are ours).
inline u16 ByteSwap16(u16 value)
{
    return static_cast<u16>(((value & 0xFF) << 8) | ((value >> 8) & 0xFF));
}

inline u32 ByteSwap32(u32 value)
{
    return (value << 24) | ((value << 8) & 0xFF0000) | ((value >> 8) & 0xFF00) | (value >> 24);
}

inline u64 ByteSwap64(u64 value)
{
    return (static_cast<u64>(ByteSwap32(static_cast<u32>(value))) << 32) | ByteSwap32(static_cast<u32>(value >> 32));
}
