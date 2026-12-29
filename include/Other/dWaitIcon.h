#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// RTTI 8WaitIcon @ 0x008CD5B4
// vtable 0x008F9F78 (vptr 0x008F9F80), offset_to_top 0, 3 entries
//
// The wait icon of the message window and of the menus that wait for the network (Layout save_wait from the shared
// archive, three animations): it slides in (G_inout), turns (G_icon_00) and slides out. It is drawn with its own layout
// unless it is attached to a pane of another layout (SetParent). Class name from the RTTI, the state names from the
// table, all other names are ours.
class WaitIcon : public ::state::Mode<WaitIcon>
{
public:
    // (inline)
    WaitIcon() : m_IsActive(0), m_IsAttached(0), m_Sound(0), m_Frame(0.0f) {}
    virtual ~WaitIcon() {} // 0x006C9CA4 slot 0x00
    // 0x006C9C64 slot 0x04 (deleting dtor)
    // 0x006C9C64 (deleting dtor)
    virtual const char* GetName(Func func) const; // 0x0082D470 slot 0x08

    // the layout and the animations are built; the machine starts hidden
    bool Initialize(); // 0x006C9808
    bool Finalize(); // 0x006C9A40
    // the state of the frame
    void Calc(); // 0x006C9B18
    // the layout is drawn while the icon is shown and not attached to another layout
    void Draw(); // 0x006C97D0
    // the root pane is attached to the pane (NULL: drawn with its own layout)
    void SetParent(nw::lyt::Pane* parent); // 0x006C9488
    // the icon slides in (from the mirrored frame when it was sliding out)
    void Show(); // 0x006C9980
    // the icon slides out (from the mirrored frame when it was sliding in)
    void Hide(); // 0x006C9BA0

    // the states (names from the table)
    void State_Idle(); // 0x006C94D0 待機
    void Trans_Idle(); // 0x006C94D4 待機
    void State_In(); // 0x006C94D8 In
    void Trans_In(); // 0x006C9558 In
    void State_Wait(); // 0x006C972C Wait
    void Trans_Wait(); // 0x006C9758 Wait
    void State_Out(); // 0x006C95E0 Out
    void Trans_Out(); // 0x006C96A4 Out

    static const Info s_StateInfos[4]; // 0x00896014

    Layout m_Layout;                                  // 0x024 save_wait
    ssys::ma::lyt::ArcResAccReader m_ResAccReader;    // 0x170 (shares the archive of g_pUnknown94F4C8 + 0x34)
    ssys::ma::lyt::Animation m_InAnim;                // 0x3B8 save_wait_in
    ssys::ma::lyt::Animation m_WaitAnim;              // 0x3E0 save_wait_wait_save
    ssys::ma::lyt::Animation m_OutAnim;               // 0x408 save_wait_out
    u8 m_IsActive;                                    // 0x430 shown (from In until Out is done)
    u8 m_IsAttached;                                  // 0x431 attached to a pane of another layout
    u32 m_Sound;                                      // 0x434 SeID (held while waiting; TalkSystem sets it)
    f32 m_Frame;                                      // 0x438 the start frame of In/Out
};
ASSERT_SIZE(WaitIcon, 0x43C);

// a wait icon is shown (the error/EULA code reads it)
extern u8 g_IsWaitIconShown;
