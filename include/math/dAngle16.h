#pragma once

#include "decomp.h"

namespace nn {
namespace math {
struct VEC3_;
}
} // namespace nn

namespace math {
class Angle16
{
public:
    // the angle of atan2(y, x) (0x4000 = a quarter turn; nearly zero y: 0 or 0x8000, nearly zero x: 0x4000 or 0xC000)
    static Angle16 Atan2(float y, float x); // 0x005667A8 | libgarden [tier A]

    // an angle of the given value (name is ours; Angle16 stays an aggregate, the stage definitions are constant
    // arrays of it)
    static Angle16 Make(u16 value)
    {
        Angle16 angle = {value};
        return angle;
    }

    // atan(i / 1024) as an angle for i = 0..1024 (name is ours)
    static u16 s_AtanTable[1025];

    u16 value; // 0x0 (name after libgarden)
};

// the conversions between radians, degrees and 16-bit angles (0x10000 = a full turn); the game reads them from memory
// (names are ours)
extern const f32 NEG_PI;
extern const f32 PI;
extern const f32 ANGLE16_TO_DEG;
extern const f32 ANGLE16_TO_RAD;
extern const f32 DEG_TO_RAD;
extern const f32 DEG_TO_ANGLE16;
extern const f32 RAD_TO_ANGLE16;
extern const f32 RAD_TO_DEG;

// the angle of Angle16::Atan2 in radians (name is ours)
f32 Atan2Rad(f32 y, f32 x); // 0x00566758

// the angle about y of the direction from from to to (Atan2 of the differences in x and z; name is ours)
Angle16 GetAngleY(const nn::math::VEC3_* from, const nn::math::VEC3_* to); // 0x00566534

// a rotation as three angles (name is ours; an aggregate: the stage definitions are arrays of it)
struct Angle16Vec3
{
    // a rotation of the given values (name is ours)
    static Angle16Vec3 Make(u16 x, u16 y, u16 z)
    {
        Angle16Vec3 rotation = {{x}, {y}, {z}};
        return rotation;
    }

    Angle16 x; // 0x0
    Angle16 y; // 0x2
    Angle16 z; // 0x4
};
ASSERT_SIZE(Angle16Vec3, 0x6);
} // namespace math
