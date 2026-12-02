#pragma once

#include "decomp.h"
#include "nn/math/math_Vector2.h"
#include "Other/dLayout.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dAnimation.h"

namespace nw {
namespace lyt {
class Group;
class Pane;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// An icon with its own layout that reacts to the touch screen (base of MapIcon): touch, select and their ok animations
// on a group, a pane that must contain the touch, and the state of the touch. Class name from the RTTI, all other
// names are ours.
// RTTI 8IconBase @ 0x008CD500
// vtable 0x008F9C28 (vptr 0x008F9C30), offset_to_top 0, 6 entries
class IconBase
{
public:
    // the values of m_State (set by Update)
    enum State : u8
    {
        STATE_NONE = 0,
        STATE_TOUCHED = 1,      // the touch began on the icon
        STATE_HELD = 2,         // held on the icon
        STATE_MOVED_AWAY = 3,   // the touch moved or was held too long
        STATE_DECIDED = 4,      // released on the icon
        STATE_RELEASED = 5,     // released outside
    };

    // (inline)
    IconBase()
        : m_pGroup(NULL), m_State(STATE_NONE), m_IsTouched(0), m_IsOkAnimPlaying(0), m_HoldFrames(0), m_pAllPane(NULL),
          m_pBoundingPane(NULL), m_IsDecided(0), m_IsSoundEnabled(0), m_TouchSe(static_cast<SeID>(0)),
          m_DecideSe(static_cast<SeID>(0))
    {
    }
    virtual ~IconBase(); // 0x006A9D80 slot 0x00
    // 0x006A9D30 slot 0x04 (deleting dtor)
    virtual void SetArcReader(ssys::ma::lyt::ArcResAccReader* reader); // 0x006A9840 slot 0x08
    virtual void Animate(); // 0x006A9838 slot 0x0C
    virtual void Draw(); // 0x006A9854 slot 0x10
    // the touch screen
    virtual void Update(); // 0x006A9870 slot 0x14

    // the pane N_All is shown or hidden
    void SetVisible(bool isVisible); // 0x006A96F4
    bool IsVisible() const; // 0x006A9D14
    // the ok animations stop, touch and select return to frame 0
    void ResetAnims(); // 0x006A9714
    // the position (in the layout) is on the bounding pane of the icon
    bool IsContain(const nn::math::VEC2& pos); // 0x006A9800

    ssys::ma::lyt::Animation m_Anim0x04;        // 0x004 (not used by MapIcon)
    ssys::ma::lyt::Animation m_TouchAnim;       // 0x02C
    ssys::ma::lyt::Animation m_TouchOkAnim;     // 0x054
    ssys::ma::lyt::Animation m_SelectAnim;      // 0x07C
    ssys::ma::lyt::Animation m_SelectOkAnim;    // 0x0A4
    ssys::ma::lyt::Animation m_Anim0xCC;        // 0x0CC (not used by MapIcon)
    nw::lyt::Group* m_pGroup;                   // 0x0F4 the group of the animations
    u8 m_State;                                 // 0x0F8 State
    u8 m_IsTouched;                             // 0x0F9
    u8 m_IsOkAnimPlaying;                       // 0x0FA
    s32 m_HoldFrames;                           // 0x0FC
    nn::math::VEC2 m_TouchPosition;             // 0x100 where the touch began (in the layout)
    ::Layout m_Layout;                          // 0x108
    nw::lyt::Pane* m_pAllPane;                  // 0x254
    nw::lyt::Pane* m_pBoundingPane;             // 0x258
    u8 m_IsDecided;                             // 0x25C
    u8 m_IsSoundEnabled;                        // 0x25D
    SeID m_TouchSe;                             // 0x260
    SeID m_DecideSe;                            // 0x264
};
ASSERT_OFFSET(IconBase, m_pGroup, 0xF4);
ASSERT_OFFSET(IconBase, m_Layout, 0x108);
ASSERT_OFFSET(IconBase, m_pAllPane, 0x254);
ASSERT_SIZE(IconBase, 0x268);
