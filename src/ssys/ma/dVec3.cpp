#include "ssys/ma/dVec3.h"

// (no address: armlink replaced every call by the only instruction, vstmia r0, {s0-s2})
ssys::ma::Vec3::Vec3(f32 fx, f32 fy, f32 fz) : nn::math::VEC3(fx, fy, fz)
{
}
