#include "Sv/dSvMail.h"

// The empty destructor and the assignment of the melody of a letter. They are not in the file of SvMail: ~SvMail
// and SvMail::operator= call them in the original (armlink replaced the call of the destructor by a nop and removed
// its body, so it has no address).
SvMailMelody::~SvMailMelody()
{
    // empty (in the original too)
}

// 0x00311C60
SvMailMelody& SvMailMelody::operator=(const SvMailMelody& other)
{
    // (open: the original copies with __ARM_common_memcpy4_8, as ARMCC does for a 64-bit member)
    data[0] = other.data[0];
    data[1] = other.data[1];
    return *this;
}
