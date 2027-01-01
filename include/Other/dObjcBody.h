#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "collision/dWorld.h"
#include "collision/dWorld_Body.h"

class Actor;

// The collision body of a character for the object check (BsObjCheckMgr): a body of the collision world that enters the
// world in every frame; a cylinder follows the position of its actor (class name after the RTTI, all other names are
// ours; the meaning of the other fields comes with their users).
// RTTI 8ObjcBody @ 0x008CD528
// vtable 0x008F9D1C (vptr 0x008F9D24), offset_to_top 0, 2 entries
class ObjcBody : public ::collision::World::Body
{
public:
    class Functor;

    ObjcBody(); // 0x006AD550
    virtual ~ObjcBody(); // 0x006AD594 slot 0x00
    // 0x006AD584 (deleting dtor)

    // the shape and the groups, the kind of push, the actor and the functor (AcPlayer: the functor of its tool)
    void Initialize(collision::Shape* shape, u32 group, u32 mask, u32 pushKind, Actor* actor,
                    Functor* functor); // 0x006AD4E8
    void SetUnknown34(u32 value); // 0x006AD3B8
    // the bounds become empty
    void ResetBounds(); // 0x006AD3C0
    // into the world of the BsObjCheckMgr for this frame
    void Update(); // 0x006AD428
    // the push of the other bodies in this frame (no contact: zero; one: m_BoundsMax; else the sum of the bounds; an
    // inline function of the original, its copy lies in the shared code and is always called; name is ours)
    inline ssys::ma::Vec3 GetPush() const; // 0x00767C14

    // whether a body of one of the groups of mask touched this one in this frame (a copy in the shared code of the
    // original; name is ours)
    bool IsTouching(u32 mask) const; // 0x00767C84

    Actor* m_pActor;            // 0x10
    ssys::ma::Vec3 m_BoundsMin; // 0x14 (in x and z; y stays 0)
    ssys::ma::Vec3 m_BoundsMax; // 0x20
    u32 m_ContactNum;           // 0x2C the pushes of this frame (cleared with the bounds)
    u32 m_TouchedGroups;        // 0x30 the groups of the bodies that touched it in this frame
    u32 m_Unknown34;            // 0x34
    Functor* m_pFunctor;        // 0x38 (AcPlayer: its ToolFunctor)
    u32 m_PushKind;             // 0x3C the row/column of the push ratios of CheckBodies (0: not pushed and only
                                // notified when the other one is 0 too)
};
ASSERT_SIZE(ObjcBody, 0x40);

inline ssys::ma::Vec3 ObjcBody::GetPush() const
{
    if (m_ContactNum == 0) {
        return ssys::ma::Vec3(0.0f, 0.0f, 0.0f);
    }
    if (m_ContactNum == 1) {
        return m_BoundsMax;
    }
    return ssys::ma::Vec3(m_BoundsMin.x + m_BoundsMax.x, m_BoundsMin.y + m_BoundsMax.y, m_BoundsMin.z + m_BoundsMax.z);
}
