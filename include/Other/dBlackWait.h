#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "state/dMode.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// RTTI 9BlackWait @ 0x008CD6B0
// vtable 0x008FA298 (vptr 0x008FA2A0), offset_to_top 0, 3 entries
class BlackWait : public ::state::Mode<BlackWait>
{
public:
    class SingletonDisposer_;
    // a layout of the load wait screen with its animation and its group
    struct WaitLayout
    {
        ::Layout m_Layout;               // 0x000
        ssys::ma::lyt::Animation m_Anim; // 0x14C
        nw::lyt::Group* m_pGroup;        // 0x174
        ~WaitLayout(); // 0x006AA7C4
    };
    BlackWait(); // ctor candidate(s) 0x001215C0 (unverified)
    virtual ~BlackWait(); // 0x006CFD64 slot 0x00
    // 0x006CFD18 slot 0x04 (deleting dtor)

    // sets the kind of the wait screen after the current and the next stage (name is ours)
    void Func6CF1CC(); // 0x006CF1CC

    static u8 s_CurrentStage; // 0x0094F4C4 (names are ours)
    static u8 s_NextStage;    // 0x0094F4C5
    static BlackWait* s_pInstance; // 0x0094F4C8
    static SingletonDisposer_* s_pDisposer; // 0x0094F4CC

    u8 m_Unknown0x24[0x10];                  // 0x024 (never accessed here)
    ssys::ma::lyt::ArcResAccReader m_Reader; // 0x034
    WaitLayout m_Layouts[5];                 // 0x27C
    ssys::ma::lyt::Animation m_Anim;         // 0x9D4
    u64 m_Time0;                             // 0xA00
    u64 m_Time1;                             // 0xA08
    u8 m_Unknown0xA10;                       // 0xA10
    u8 m_Unknown0xA11;                       // 0xA11
    u8 m_Unknown0xA12;                       // 0xA12
    u8 m_Unknown0xA13;                       // 0xA13
    u8 m_Unknown0xA14;                       // 0xA14
};
