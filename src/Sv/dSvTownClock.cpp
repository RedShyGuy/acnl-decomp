#include "Sv/dSvTown.h"
// 0x0020DEC0 (name is ours)
void SvTownClock::ClearBeforeFirstDay()
{
    flags &= ~1;
}

// 0x0020DED0 (name is ours)
void SvTownClock::SetBeforeFirstDay()
{
    flags |= 1;
}

// 0x0020DEE0 (name is ours)
void SvTownClock::ResetBeforeFirstDay()
{
    flags &= ~1;
}

// 0x00713EFC (name is ours)
bool SvTownClock::IsBeforeFirstDay() const
{
    return flags & 1;
}
