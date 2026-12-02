#pragma once

#include "decomp.h"
#include "ssys/ma/lyt/dAnimation.h"

namespace nw {
namespace lyt {
class Group;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class Layout;
class ResAccInterface;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The in and the out animation of the group G_inout_00 of a layout (<name>_in_s.bclan / <name>_out_s.bclan; used by
// Passport). There is no RTTI; all names are ours.
class InOutAnimation
{
public:
    // the animation that runs (m_State)
    enum State : u8
    {
        STATE_IN = 0,
        STATE_OUT = 1,
        STATE_NONE = 2,
    };
    // the files of the animations
    struct Description
    {
        const ssys::ma::lyt::ResAccInterface* resAcc;  // 0x0
        const char* name;                              // 0x4 the layout name the file names start with
    };

    InOutAnimation(); // 0x002B8234
    ~InOutAnimation(); // 0x002B8260

    // the animations of the layout
    void Initialize(const Description& desc, ssys::ma::lyt::Layout* layout); // 0x002B8054
    // the animation of m_State runs (true: none runs or it has ended)
    bool Update(); // 0x002B8110
    // the layout is shown as at the end of the in animation
    void SetInEnd(); // 0x002B81D8
    void SetState(u8 state); // 0x002B822C

    ssys::ma::lyt::Layout* m_pLayout;          // 0x00
    ssys::ma::lyt::Animation m_InAnim;         // 0x04
    ssys::ma::lyt::Animation m_OutAnim;        // 0x2C
    nw::lyt::Group* m_pGroup;                  // 0x54 G_inout_00
    u8 m_State;                                // 0x58 State
};
ASSERT_OFFSET(InOutAnimation, m_OutAnim, 0x2C);
ASSERT_OFFSET(InOutAnimation, m_pGroup, 0x54);
ASSERT_SIZE(InOutAnimation, 0x5C);
