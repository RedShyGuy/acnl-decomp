#pragma once

#include "decomp.h"
#include "state/dMode.h"

// RTTI 7Caution @ 0x008CD3A8
// vtable 0x008F90DC (vptr 0x008F90E4), offset_to_top 0, 3 entries
class Caution : public ::state::Mode<Caution>
{
public:
    class SingletonDisposer_;
    Caution(); // ctor address unknown
    virtual void vf_0x00(); // 0x0060CFF0 slot 0x00 | virtual slot, introduced by Caution
    virtual void vf_0x04(); // 0x0060CFB8 slot 0x04 | virtual slot, introduced by Caution
    static Caution* s_pInstance; // 0x009524CC

    // (game code, not decompiled yet; names are ours) loads the layout / its calculation / registers the layout with
    // the LayoutMgr while it is shown
    void Initialize(); // 0x0060CE64
    void Calc(); // 0x0060CED8
    void Draw(); // 0x0060CE38
};
