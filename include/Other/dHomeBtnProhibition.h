#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace sead {
class Heap;
}

// RTTI 18HomeBtnProhibition @ 0x008CC850
// vtable 0x008F4730 (vptr 0x008F4738), offset_to_top 0, 3 entries
// The notices "the HOME Button cannot be used now" (layout ng_home) and "the camera cannot be used now" (layout cmr_ng
// of the archive of the camera shutter) on the bottom screen: each comes in, stays SHOW_FRAMES frames and goes out.
// A singleton of the system task (class name after the RTTI, all other names are ours).
class HomeBtnProhibition : public ::state::Mode<HomeBtnProhibition>
{
public:
    class SingletonDisposer_;

    // m_Flags: the phase of each notice
    enum Flag
    {
        FLAG_HOME_IN = 1 << 0,
        FLAG_HOME_SHOWN = 1 << 1,
        FLAG_HOME_OUT = 1 << 2,
        FLAG_CAMERA_IN = 1 << 3,
        FLAG_CAMERA_SHOWN = 1 << 4,
        FLAG_CAMERA_OUT = 1 << 5,
    };
    // the frames a notice stays after it came in
    static const s32 SHOW_FRAMES = 30;

    HomeBtnProhibition()
        : m_IsHomeVisible(false), m_IsCameraVisible(false), m_HomeTimer(0), m_CameraTimer(0), m_Flags(0)
    {
    }
    virtual ~HomeBtnProhibition();

    static HomeBtnProhibition* createInstance(sead::Heap* heap); // 0x0011DD40

    // loads the two archives and builds the layouts (both start out of the screen)
    void Initialize(); // 0x002E35D4
    // UpdateNotices, then animates the layouts
    void Calc(); // 0x002E3838
    // registers the layouts with the LayoutMgr
    void Draw(); // 0x002E32F0
    // the phases of the two notices
    void UpdateNotices(); // 0x002E3320

    static HomeBtnProhibition* s_pInstance;               // 0x00953CD0
    static SingletonDisposer_* s_pSingletonDisposer;       // 0x00953CD4

    u32 m_SingletonDisposerBuf[4];                 // 0x024 (SingletonDisposer_, built by createInstance)
    ssys::ma::lyt::ArcResAccReader m_HomeArcReader;   // 0x034 Layout/common/ng_home.arc
    ssys::ma::lyt::ArcResAccReader m_CameraArcReader; // 0x27C Layout/camera/cmr_shutter.arc (CameraShutter shares it)
    Layout m_HomeLayout;                           // 0x4C4 ng_home
    Layout m_CameraLayout;                         // 0x610 cmr_ng
    ssys::ma::lyt::Animation m_HomeInAnim;         // 0x75C
    ssys::ma::lyt::Animation m_HomeOutAnim;        // 0x784
    ssys::ma::lyt::Animation m_CameraInAnim;       // 0x7AC
    ssys::ma::lyt::Animation m_CameraOutAnim;      // 0x7D4
    bool m_IsHomeVisible;                          // 0x7FC (cleared when the notice went out)
    bool m_IsCameraVisible;                        // 0x7FD
    s32 m_HomeTimer;                               // 0x800 the frames left of FLAG_HOME_SHOWN
    s32 m_CameraTimer;                             // 0x804
    u8 m_Flags;                                    // 0x808 Flag
};
ASSERT_OFFSET(HomeBtnProhibition, m_SingletonDisposerBuf, 0x24);
ASSERT_OFFSET(HomeBtnProhibition, m_CameraArcReader, 0x27C);
ASSERT_OFFSET(HomeBtnProhibition, m_HomeLayout, 0x4C4);
ASSERT_OFFSET(HomeBtnProhibition, m_CameraLayout, 0x610);
ASSERT_OFFSET(HomeBtnProhibition, m_HomeInAnim, 0x75C);
ASSERT_OFFSET(HomeBtnProhibition, m_CameraOutAnim, 0x7D4);
ASSERT_OFFSET(HomeBtnProhibition, m_IsHomeVisible, 0x7FC);
ASSERT_OFFSET(HomeBtnProhibition, m_HomeTimer, 0x800);
ASSERT_OFFSET(HomeBtnProhibition, m_Flags, 0x808);
ASSERT_SIZE(HomeBtnProhibition, 0x80C);
