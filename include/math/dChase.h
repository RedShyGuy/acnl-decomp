#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// Game math helpers next to math::GetAngleY that are not decompiled yet (names are ours).

namespace math {
// moves x and z of value towards target by step (step 0: only the test); true when value reached target (it is set to
// it); y is not changed
bool ChaseXZ(nn::math::VEC3* value, const nn::math::VEC3* target, f32 step); // 0x00566294
} // namespace math
