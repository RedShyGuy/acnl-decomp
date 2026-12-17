#pragma once

#include "decomp.h"
#include "state/dMode.h"

// RTTI 4Wipe @ 0x008CD258
// vtable 0x008F859C (vptr 0x008F85A4), offset_to_top 0, 3 entries
class Wipe : public ::state::Mode<Wipe>
{
public:
    Wipe(); // (the constructor is inlined in Create 0x0052BEC4; the class is not decompiled yet)
    virtual void vf_0x00(); // 0x0052C45C slot 0x00 | virtual slot, introduced by Wipe
    virtual void vf_0x04(); // 0x0052C41C slot 0x04 | virtual slot, introduced by Wipe

    // (game code, not decompiled yet; names are ours) builds the two wipes of s_pInstances (in the layout allocator) /
    // calls the function of the state
    static void Create(); // 0x0052BEC4
    void Calc(); // 0x0052BE08

    // (name is ours)
    static Wipe* s_pInstances[2];
};
