#pragma once

#include "decomp.h"

namespace nn {
namespace math {

// the plain data of a VEC3 (resources hold it; the name is from the reference symbols)
struct VEC3_
{
    f32 x;
    f32 y;
    f32 z;
};
ASSERT_SIZE(VEC3_, 0xC);

struct VEC3 : public VEC3_
{
    VEC3() {}
    VEC3(f32 fx, f32 fy, f32 fz)
    {
        x = fx;
        y = fy;
        z = fz;
    }
    VEC3(const VEC3_& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }

    // (the copies in the shared area are called by the collision code of the game)
    DECOMP_EMIT_COPY VEC3 operator+(const VEC3& v) const { VEC3 r = { x + v.x, y + v.y, z + v.z }; return r; } // 0x00750ECC
    DECOMP_EMIT_COPY VEC3 operator-(const VEC3& v) const { VEC3 r = { x - v.x, y - v.y, z - v.z }; return r; } // 0x00750E74
    DECOMP_EMIT_COPY VEC3 operator*(f32 f) const { VEC3 r = { x * f, y * f, z * f }; return r; } // 0x00750EA4
    // (inline: the components are added one after the other, e.g. AcInsectFieldSwim::CanSwim)
    VEC3& operator+=(const VEC3_& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    // the zero vector (inline: a function-local static, e.g. in the static initializer of
    // hid_GyroscopeReader.cpp; the name is ours)
    static const VEC3& Zero()
    {
        // 0x00AF91C4
        static const VEC3 s_Zero(0.0f, 0.0f, 0.0f);
        return s_Zero;
    }
};
ASSERT_SIZE(VEC3, 0xC);

} // namespace math
} // namespace nn
