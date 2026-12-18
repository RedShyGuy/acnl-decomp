// The displays of the Able Sisters in the save data (SvAbleDisplays, Sv/dSvTown.h; all names are ours).

#include "Sv/dSvTown.h"

// 0x001E06A0 (name is ours)
void SvAbleDisplays::ResetToTemplate()
{
    for (u32 i = 0; i < 8; i++) {
        ableDisplayPattern[i].ResetToTemplate(22);
    }
}

// 0x001E06D0 (name is ours)
void SvAbleDisplays::Clear()
{
    for (u32 i = 0; i < 8; i++) {
        ableDisplayPattern[i].Clear();
    }
}

// 0x001E0738 (name is ours)
SvAbleDisplays::SvAbleDisplays()
{
    // (only the members are constructed)
}
