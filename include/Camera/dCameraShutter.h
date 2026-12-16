#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The shutter when the player takes a photo (layout cmr_shutter from the archive of HomeBtnProhibition, the animation
// cmr_shutter_shutter on the group G_shut_00); a member of AcPhotoMgr and photo::Mgr, which call its functions. Class name
// from the RTTI, all other names are ours.
// RTTI 13CameraShutter @ 0x008CB9AC
// vtable 0x008EF22C (vptr 0x008EF234), offset_to_top 0, 3 entries
class CameraShutter : public ::state::Mode<CameraShutter>
{
public:
    // (inline in the owners)
    CameraShutter() {}
    ~CameraShutter() override; // 0x0022C210 slot 0x00
    // 0x0022C1E0 (deleting dtor)

    // the animation is taken from the group again
    void Stop(); // 0x0022C080
    // the layout is drawn on the top screen this frame
    void Register(); // 0x0022C0BC
    // the layout and the animation are built
    void Initialize(); // 0x0022C0D8
    void UnbindAllAnimation(); // 0x0022C160
    // the animation is bound to the group from its first frame (nothing while it is bound)
    void Start(); // 0x0022C168
    // the next frame
    void Calc(); // 0x0022C1C4
    // (inline; copies in the shared area) the animation is bound (Start until Stop) / at its end
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsActive() const { return m_Anim.m_IsBound; } // 0x00714324
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsDone() const { return m_Anim.IsDone(); } // 0x00750DE4

    Layout m_Layout;                              // 0x024 cmr_shutter
    ssys::ma::lyt::ArcResAccReader m_ResAccReader; // 0x170 (shares the archive of HomeBtnProhibition)
    ssys::ma::lyt::Animation m_Anim;              // 0x3B8 cmr_shutter_shutter
};
ASSERT_OFFSET(CameraShutter, m_Layout, 0x24);
ASSERT_OFFSET(CameraShutter, m_ResAccReader, 0x170);
ASSERT_OFFSET(CameraShutter, m_Anim, 0x3B8);
ASSERT_SIZE(CameraShutter, 0x3E0);
