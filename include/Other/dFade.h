#pragma once

#include "decomp.h"
#include "state/dMode.h"

// RTTI 4Fade @ 0x008CD24C
// vtable 0x008F8588 (vptr 0x008F8590), offset_to_top 0, 3 entries
class Fade : public ::state::Mode<Fade>
{
public:
    Fade(); // (the constructor is inlined in Create 0x0052AA64; the class is not decompiled yet)
    virtual void vf_0x00(); // 0x0052B114 slot 0x00 | virtual slot, introduced by Fade
    virtual void vf_0x04(); // 0x0052B0C4 slot 0x04 | virtual slot, introduced by Fade

    // (game code, not decompiled yet; names are ours) builds the two fades of s_pInstances (in the layout allocator) /
    // calls the function of the state
    static void Create(); // 0x0052AA64
    void Calc(); // 0x0052A9A8

    // (name is ours)
    static Fade* s_pInstances[2];
};
