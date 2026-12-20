#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

namespace collision {
class World;
} // namespace collision
struct FieldRect;

namespace bgcheck {
// the movement test of the actors against the collision: the cylinder of an actor that moves from one position to
// another is tested against the field objects, the walls between the units of different heights, the boxes of the
// background (MoveBg) and the cylinders of the other actors (src/bgcheck/dMoveTest.cpp; names are ours; the test itself
// is not decompiled yet)
struct MoveTest
{
    MoveTest(); // 0x006153BC
    ~MoveTest() {}
    // (the first three words become zero; name is ours)
    void Reset(); // 0x006153A4
    // the default mask of the test
    static u32 GetDefaultMask(); // 0x00615238
    // a body of radius moves from from to to (actor: the moving actor, NULL for none)
    void Test(const nn::math::VEC3* to, const nn::math::VEC3* from, void* actor, f32 radius, u32 unknown2, u32 mask,
              u32 unknown3); // 0x0061553C
    // the test hit something of mask
    bool IsHit(u32 mask) const; // 0x0075EC1C

    u8 _0[0x4C];
};

// the bodies of the field objects around a movement (AddFgCylinders)
extern collision::World g_FgObjectWorld;
// the walls between units of different heights around a movement (AddGroundWalls)
extern collision::World g_GroundWallWorld;

// the cylinders of the field objects in rect into world: the items with a collision radius (fgobj::FgModel) and the
// snowmen
void AddFgCylinders(collision::World* world, const FieldRect* rect); // 0x007083EC
// the walls of the units in rect into world; returns their number (flags is not read)
u32 AddGroundWalls(collision::World* world, const FieldRect* rect, u32 flags); // 0x00708B50
} // namespace bgcheck
