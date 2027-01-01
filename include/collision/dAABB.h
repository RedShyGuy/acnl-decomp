#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "collision/dShape.h"

namespace collision {
// an axis-aligned box of the collision world (names are ours)
// RTTI N9collision4AABBE @ 0x008D40F0
// vtable 0x0090C278 (vptr 0x0090C280), offset_to_top 0, 3 entries
class AABB : public ::collision::Shape
{
public:
    AABB(); // 0x006F8910
    virtual ~AABB(); // 0x006F892C slot 0x00
    // 0x006F8928 (deleting dtor)
    void Translate(const ssys::ma::Vec3& offset); // 0x006F87AC slot 0x08

    void Set(const ssys::ma::Vec3& min, const ssys::ma::Vec3& max); // 0x006F88DC
    // a box of width (x) and depth (z) around base, from base up to base.y + height
    void SetFromBase(const ssys::ma::Vec3& base, f32 width, f32 depth, f32 height); // 0x006F8884

    ssys::ma::Vec3 m_Min; // 0x08
    ssys::ma::Vec3 m_Max; // 0x14
};
ASSERT_SIZE(AABB, 0x20);
} // namespace collision
