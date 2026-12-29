#include "Sv/dSvMail.h"

// The empty destructor of the melody of a letter. It is not in the file of SvMail: ~SvMail calls it in the
// original (armlink replaced the call by a nop and removed the body, so it has no address).
SvMailMelody::~SvMailMelody()
{
    // empty (in the original too)
}
