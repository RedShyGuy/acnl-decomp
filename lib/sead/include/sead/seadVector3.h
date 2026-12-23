#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "sead/seadBaseVec3.h"

namespace sead {
// Instantiations found in the binary:
//   sead::Vector3<int>  typeinfo 0x008D2164
// (member names are ours)
template <typename T>
class Vector3 : public BaseVec3<T>
{
public:
    Vector3() {}
    Vector3(T x_, T y_, T z_)
    {
        this->x = x_;
        this->y = y_;
        this->z = z_;
    }

    // the point at t between a (0) and b (1)
    template <typename T1>
    void setLerp(const Vector3& a, const Vector3& b, T1 t)
    {
        this->x = a.x + (b.x - a.x) * t;
        this->y = a.y + (b.y - a.y) * t;
        this->z = a.z + (b.z - a.z) * t;
    }

    static const Vector3 zero;
    static const Vector3 ones;
};

// sead::Vector3<f32> is laid out like nn::math::VEC3, the type of the CalcCtr functions (names are
// ours)
inline nn::math::VEC3& toVEC3(Vector3<f32>& v)
{
    return reinterpret_cast<nn::math::VEC3&>(v);
}

inline const nn::math::VEC3& toVEC3(const Vector3<f32>& v)
{
    return reinterpret_cast<const nn::math::VEC3&>(v);
}
} // namespace sead
