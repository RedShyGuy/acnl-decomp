#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"

namespace nw {
namespace lyt {
class Group;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// A window of the menus that comes in and goes out with the animations "<layout>_in" / "<layout>_out" of the group
// G_inout_00 (or G_inout). Class name from the RTTI, all other names are ours.
// RTTI 11InOutWindow @ 0x008CB2E0
// vtable 0x008ECB8C (vptr 0x008ECB94), offset_to_top 0, 13 entries
class InOutWindow
{
public:
    // the arguments of Initialize
    struct InitArg
    {
        ssys::ma::lyt::ArcResAccReader* reader;  // 0x00 (NULL: the window reads its own archive)
        const char* name;                        // 0x04 the name of the layout ("<name>.bclyt")
        u32 cmdCacheSize;                        // 0x08
        bool isUpper;                            // 0x0C the window is drawn on the upper screen
    };

    // the animation of StartAnimation
    enum AnimKind
    {
        ANIM_IN = 0,
        ANIM_OUT = 1,
    };

    InOutWindow(); // 0x001CBE40 (name after the RTTI)
    // 0x001CBE88 (deleting dtor)
    virtual ~InOutWindow(); // 0x001CBEB8 slot 0x00
    // (meaning open; true here)
    virtual bool vf_0x08(); // 0x001CBD18 slot 0x08
    // once: the archive (ReadArchive / GetReader when arg has no reader), Setup and OnSetup; false while it is read
    virtual bool Initialize(InitArg& arg); // 0x001CBC8C slot 0x0C
    virtual void Update(); // 0x001CBD20 slot 0x10
    // the layout is registered on its screen
    virtual void Draw(); // 0x001CBC4C slot 0x14
    // the animations are unbound and the hand cursor disabled
    virtual bool Finalize(); // 0x001CBD48 slot 0x18
    // the own archive of the window is read (true here)
    virtual bool ReadArchive(); // 0x001CBBCC slot 0x1C
    // the reader of the own archive (NULL here)
    virtual ssys::ma::lyt::ArcResAccReader* GetReader(); // 0x001CBBC4 slot 0x20
    // (meaning open; false here)
    virtual bool vf_0x24(); // 0x0070EF58 slot 0x24
    // the layout, its in/out animations and their group, then SetupExtra
    virtual void Setup(const InitArg& arg); // 0x001CBAA8 slot 0x28
    // the parts of the derived windows (empty here)
    virtual void SetupExtra(const InitArg& arg); // 0x001CBAA4 slot 0x2C
    // after Setup (empty here)
    virtual void OnSetup(); // 0x001CBA2C slot 0x30

    // the running animation: false while it plays (it ends unbound)
    bool UpdateAnimation(); // 0x001CBA30
    // the in animation at its first frame (the window is out of sight)
    void ResetToOut(); // 0x001CBBD4
    // the layout as at the end of the in animation (name is ours)
    void SetInEnd(); // 0x00569420
    // the in or out animation starts (AnimKind)
    void StartAnimation(s32 kind); // 0x001CBDA8

    ::Layout m_Layout;                          // 0x004
    ssys::ma::lyt::Animation m_InAnim;          // 0x150
    ssys::ma::lyt::Animation m_OutAnim;         // 0x178
    ssys::ma::lyt::Animation* m_pCurrentAnim;   // 0x1A0
    nw::lyt::Group* m_pGroup;                   // 0x1A4 G_inout_00 / G_inout
    nw::lyt::Group* m_pCurrentGroup;            // 0x1A8 the group of the running animation
    bool m_IsInitialized;                       // 0x1AC
    bool m_IsUpper;                             // 0x1AD drawn on the upper screen
};
ASSERT_OFFSET(InOutWindow, m_Layout, 0x4);
ASSERT_OFFSET(InOutWindow, m_InAnim, 0x150);
ASSERT_OFFSET(InOutWindow, m_pCurrentAnim, 0x1A0);
ASSERT_OFFSET(InOutWindow, m_IsInitialized, 0x1AC);
ASSERT_SIZE(InOutWindow, 0x1B0);
