#include "Other/dBitFlag40.h"

// 0x00304068 (name is ours)
void BitFlag40::Set(u32 bit, bool on)
{
    u8* bits = &m_Bits[bit >> 3];
    const u8 mask = 1 << (bit & 7);
    if (on) {
        if (bit < BIT_NUM) {
            *bits |= mask;
        }
    } else {
        if (bit < BIT_NUM) {
            *bits &= ~mask;
        }
    }
}

// 0x00307CE0 (name is ours)
bool BitFlag40::Test(u32 bit) const
{
    if (bit >= BIT_NUM) {
        return false;
    }
    return (m_Bits[bit >> 3] >> (bit & 7)) & 1;
}
