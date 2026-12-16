#include "Other/dBitFlag4.h"

// 0x00814C80 (name is ours)
void BitFlag4::Set(u32 bit, bool on)
{
    u8* bits = &(&m_Bits)[bit >> 3];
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
