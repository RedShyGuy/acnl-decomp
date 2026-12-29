#pragma once

#include "decomp.h"
#include "collision/dWorld.h"
#include "nn/math/math_Vector3.h"
#include "sead/seadCheckedArray.h"

class Actor;
struct FieldRect;

namespace bgcheck {
// the movement test of the actors against the collision: the cylinder of an actor that moves from one position to
// another is tested against the field objects, the walls between the units of different heights, the boxes of the
// background (MoveBg) and the cylinders of the other actors (src/bgcheck/dMoveTest.cpp; names are ours)
struct MoveTest
{
    // the side of the moving actor that a hit touched (by the direction of the contact normal relative to the facing
    // of the actor: front within 0x2100 on both sides, back within 0x2000) and the raise onto the ground
    enum Flag
    {
        HIT_FRONT = 1 << 0,
        HIT_SIDE_PLUS = 1 << 1,  // 0x2100..0x5FFF to the facing
        HIT_SIDE_MINUS = 1 << 2, // 0xA000..0xDEFF to the facing
        HIT_BACK = 1 << 3,
        HIT_SIDES = HIT_FRONT | HIT_SIDE_PLUS | HIT_SIDE_MINUS | HIT_BACK,
        RAISED_TO_GROUND = 1 << 4, // (mask 0x40) the end position was below the ground and was raised onto it
    };
    // a hit of the last test: the normal of its first contact and the group of the body
    struct Hit
    {
        Hit(); // 0x006153B8

        nn::math::VEC3 normal; // 0x0
        u32 group;             // 0xC
    };

    MoveTest(); // 0x006153BC
    // empty and out of line: the destructors of its owners call it, armlink replaced the calls by nop and
    // removed its body (no address)
    ~MoveTest();
    // forgets the hits of the last test
    void Reset(); // 0x006153A4
    // the default mask of the test
    static u32 GetDefaultMask(); // 0x00615238
    // a body of the group with the radius moves from from to *to; *to becomes the end position (pushed out of what it
    // touched). actor: the moving actor (NULL for none; its MoveBg touches and its facing for the hit sides);
    // unknown3: not 0 tests the walls even without a movement in x and z
    void Test(nn::math::VEC3* to, const nn::math::VEC3* from, Actor* actor, f32 radius, u32 group, u32 mask,
              u32 unknown3); // 0x0061553C
    // the test hit something of mask (Flag)
    bool IsHit(u32 mask) const; // 0x0075EC1C

    u32 m_Flags;                        // 0x00 Flag
    u32 m_PrevFlags;                    // 0x04 the flags of the test before
    u32 m_HitNum;                       // 0x08
    sead::CheckedArray<Hit, 4> m_Hits;  // 0x0C
};
ASSERT_SIZE(MoveTest, 0x4C);

// the bodies of the field objects around a movement (AddFgCylinders)
extern collision::World g_FgObjectWorld;
// the walls between units of different heights around a movement (AddGroundWalls)
extern collision::World g_GroundWallWorld;

// the cylinders of the field objects in rect into world: the items with a collision radius (fgobj::FgModel) and the
// snowmen
void AddFgCylinders(collision::World* world, const FieldRect* rect); // 0x007083EC
// the walls of the units in rect into world; returns their number (flags is not read)
u32 AddGroundWalls(collision::World* world, const FieldRect* rect, u32 flags); // 0x00708B50
// the rectangle of units around a movement from from to to (half a step more at both ends, one unit more on all
// sides)
FieldRect MakeTestRect(const nn::math::VEC3* from, const nn::math::VEC3* to); // 0x006150A4
// the push out of the hits (num of them, size bytes) for a sphere at center: the deepest contact per normal; one
// normal pushes along it, more push along the middle of their pushes by the deepest one (only in x and z)
void ResolveHits(nn::math::VEC3* out, const collision::World::Hit* hits, u32 size, s32 num,
                                 const nn::math::VEC3* center, u32 group); // 0x007086E8
// the hits that count for a body of the group at center into out (outSize bytes): sorted by the group of their body
// (field objects, MoveBg, guard boxes, walls, upper walls, the rest), without the hits that some stages ignore; their
// number
s32 FilterHits(collision::World::Hit* out, u32 outSize, const collision::World::Hit* hits, u32 size, s32 num,
                               const nn::math::VEC3* center, u32 group); // 0x007095C4
} // namespace bgcheck
