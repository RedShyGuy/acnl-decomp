#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"

// Helpers of the field in other game files (names are ours).

// the height of a triangle at the x/z position of a point (a, b, c: the corners)
f32 GetTriangleHeight(const ssys::ma::Vec3& pos, const ssys::ma::Vec3& a, const ssys::ma::Vec3& b,
                      const ssys::ma::Vec3& c); // 0x006F7360
// the height of the water surface (32)
f32 GetWaterSurfaceHeight(); // 0x006F9A5C
