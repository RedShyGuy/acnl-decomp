#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

namespace ssys {
namespace ma {
// the vector of the game: nn::math::VEC3 with copies component by component
// (name from the RTTI of ModuleIndoor, IDelegate2R<ssys::ma::Vec3 const&, ssys::ma::Vec3 const&, bool>)
struct Vec3 : public nn::math::VEC3
{
    Vec3() {}
    // (in dVec3.cpp: one instruction, armlink put it in the place of the calls)
    Vec3(f32 fx, f32 fy, f32 fz);
    Vec3(const Vec3& v) : nn::math::VEC3(v.x, v.y, v.z) {} // 0x0056AEB4
    Vec3(const nn::math::VEC3_& v) : nn::math::VEC3(v.x, v.y, v.z) {}

    Vec3& operator=(const Vec3& v) // 0x0056AEC0
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    Vec3& operator=(const nn::math::VEC3_& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    Vec3 operator+(const Vec3& v) const // 0x00750ECC
    {
        Vec3 result;
        result.x = x + v.x;
        result.y = y + v.y;
        result.z = z + v.z;
        return result;
    }
    Vec3 operator-(const Vec3& v) const // 0x00750E74
    {
        Vec3 result;
        result.x = x - v.x;
        result.y = y - v.y;
        result.z = z - v.z;
        return result;
    }
    Vec3 operator*(f32 f) const // 0x00750EA4
    {
        Vec3 result;
        result.x = x * f;
        result.y = y * f;
        result.z = z * f;
        return result;
    }
};
ASSERT_SIZE(Vec3, 0xC);
} // namespace ma
} // namespace ssys
