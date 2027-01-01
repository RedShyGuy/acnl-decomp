#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"

// Game math helpers next to math::GetAngleY that are not decompiled yet (names are ours).

namespace math {
// moves x and z of value towards target by step (step 0: only the test); true when value reached target (it is set to
// it); y is not changed
bool ChaseXZ(ssys::ma::Vec3* value, const ssys::ma::Vec3* target, f32 step); // 0x00566294

// (inline) value goes down by step to min, the last step may be shorter
template <typename T>
inline void ChaseDown(T& value, T step, T min)
{
    if (value != min) {
        if (value >= step) {
            value -= step;
        } else {
            value = min;
        }
    }
}
} // namespace math
