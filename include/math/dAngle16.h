#pragma once

#include "decomp.h"
#include "nn/math/math_Api.h"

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
    static s16 Atan2(float y, float x); // 0x005667A8 | libgarden [tier A]

    // (inline; the constant angles of the game are constructed at run time)
    Angle16() : value(0) {} // 0x007C8A08
    Angle16(s16 value) : value(value) {} // 0x00304000

    // atan(i / 1024) as an angle for i = 0..1024 (name is ours)
    static u16 s_AtanTable[1025];

    s16 value; // 0x0 (name after libgarden)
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
s16 GetAngleY(const nn::math::VEC3_* from, const nn::math::VEC3_* to); // 0x00566534

// the sine and the cosine of an angle (inline; the angle is a signed value; names are ours)
inline f32 SinIdx(s16 angle)
{
    return nn::math::SinIdx(angle);
}
inline f32 CosIdx(s16 angle)
{
    return nn::math::CosIdx(angle);
}

// the values of a rotation (an aggregate: the stage definitions are constant arrays of it; name after nn::math::VEC3_)
struct Angle16Vec3_
{
    u16 x; // 0x0
    u16 y; // 0x2
    u16 z; // 0x4
};
ASSERT_SIZE(Angle16Vec3_, 0x6);

// a rotation as three angles (name is ours)
struct Angle16Vec3
{
    // (inline)
    Angle16Vec3() {}
    Angle16Vec3(s16 x, s16 y, s16 z) : x(x), y(y), z(z) {}
    Angle16Vec3(const Angle16& x, const Angle16& y, const Angle16& z) : x(x), y(y), z(z) {}
    Angle16Vec3(const Angle16Vec3_& values) : x(values.x), y(values.y), z(values.z) {}

    Angle16 x; // 0x0
    Angle16 y; // 0x2
    Angle16 z; // 0x4
};
ASSERT_SIZE(Angle16Vec3, 0x6);
} // namespace math
