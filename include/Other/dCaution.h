#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "state/dMode.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// RTTI 7Caution @ 0x008CD3A8
// vtable 0x008F90DC (vptr 0x008F90E4), offset_to_top 0, 3 entries
class Caution : public ::state::Mode<Caution>
{
public:
    class SingletonDisposer_;
    Caution(); // ctor address unknown
    virtual ~Caution(); // 0x0060CFF0 slot 0x00
    // 0x0060CFB8 (deleting dtor)
    static Caution* s_pInstance; // 0x009524CC
    // (name is ours)
    static SingletonDisposer_* s_pDisposer; // 0x009524D0

    // (game code, not decompiled yet; names are ours) loads the layout / its calculation / registers the layout with
    // the LayoutMgr while it is shown
    void Initialize(); // 0x0060CE64
    void Calc(); // 0x0060CED8
    void Draw(); // 0x0060CE38

    u8 m_Unknown0x24[0x10];                  // 0x024 (never accessed here)
    ssys::ma::lyt::ArcResAccReader m_Reader; // 0x034
    ::Layout m_Layout;                       // 0x27C
    ssys::ma::lyt::Animation m_InAnim;       // 0x3C8
    ssys::ma::lyt::Animation m_OutAnim;      // 0x3F0
    u8 m_IsOpen;                             // 0x418
    u8 m_AnimFlags;                          // 0x419
};
