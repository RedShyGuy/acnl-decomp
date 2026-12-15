#include "Other/dBitFlag96.h"

// 0x00814E2C (name is ours)
void BitFlag96::Set(u32 bit, bool on)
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
