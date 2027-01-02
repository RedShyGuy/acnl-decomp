#include "Other/dBitFlag.h"

// the copies of the members in the shared code
// 0x00304068 (name is ours)
template void BitFlag<40u>::Set(u32 bit, bool on);
// 0x00307CE0 (name is ours)
template bool BitFlag<40u>::Test(u32 bit) const;
// 0x00316964 (name is ours)
template bool BitFlag<96u>::Test(u32 bit) const;
// 0x00316984 (name is ours)
template bool BitFlag<7u>::Test(u32 bit) const;
// 0x003169A4 (name is ours)
// 0x00814DB4 (copy)
template void BitFlag<7u>::Set(u32 bit, bool on);
// 0x003169F4 (name is ours)
template void BitFlag<11u>::Set(u32 bit, bool on);
// 0x00317B54 (name is ours)
template bool BitFlag<8u>::Test(u32 bit) const;
// 0x00317BE8 (name is ours)
// 0x00814CD0 (copy)
template void BitFlag<8u>::Set(u32 bit, bool on);
// 0x00814C30 (name is ours)
template void BitFlag<19u>::Set(u32 bit, bool on);
// 0x00814C80 (name is ours)
template void BitFlag<4u>::Set(u32 bit, bool on);
// 0x00814D8C (name is ours)
template void BitFlag<9u>::Clear(u32 bit);
// 0x00814E2C (name is ours)
template void BitFlag<96u>::Set(u32 bit, bool on);
