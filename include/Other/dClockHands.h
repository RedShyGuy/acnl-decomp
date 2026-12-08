#pragma once

#include "decomp.h"
#include "nn/math/math_MTX34.h"

namespace g3d {
class SkeletalModel;
} // namespace g3d
namespace nw {
namespace gfx {
class SkeletalModel;
} // namespace gfx
} // namespace nw

// The hands of a clock model: the joints "kh_j" (hour) and "km_j" (minute) turn by the time of the game (112 bytes;
// code at 0x0058E50C..0x0058E764 next to FtrClockDisplay, called from the modules; no RTTI, all names are ours).
struct ClockHands
{
    ClockHands(); // 0x0058E73C
    ~ClockHands(); // 0x0058E758

    // (game code, not decompiled yet) the joints turn by the time / the joints of the names / of the indices
    void Update(); // 0x0058E50C
    void Setup(g3d::SkeletalModel* model); // 0x0058E6C0
    void Setup(g3d::SkeletalModel* model, s32 hourJoint, s32 minuteJoint); // 0x0058E70C

    s32 m_HourJoint;                   // 0x00
    s32 m_MinuteJoint;                 // 0x04
    nw::gfx::SkeletalModel* m_pModel;  // 0x08
    nn::math::MTX34 m_HourMatrix;      // 0x0C the joint before it was turned
    nn::math::MTX34 m_MinuteMatrix;    // 0x3C
    bool m_IsSaved;                    // 0x6C the matrices are saved
};
ASSERT_SIZE(ClockHands, 0x70);
