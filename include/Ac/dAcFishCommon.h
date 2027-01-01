#pragma once

#include "decomp.h"
#include "Ac/dAcObjectBase.h"

namespace nn {
namespace math {
struct MTX34;
} // namespace math
} // namespace nn

// The base of the fish and sea creature actors (class name after the RTTI, the rest is ours): the fish id from the
// argument of the process, the item and the model path of the fish, and the turning towards the target position with
// a bend of the body (m_TurnBend, m_TurnBend2; the modules read them). The derived classes (AcFishFieldBase and the
// fish of the modules) implement SetupFish / CleanupFish.
// RTTI 12AcFishCommon @ 0x008CB37C
// vtable 0x0083EEE8 (vptr 0x0083EEF0), offset_to_top 0, 39 entries
// vtable 0x0083F2D8 (vptr 0x0083F2E0), offset_to_top 0, 39 entries
// vtable 0x0083F0A8 (vptr 0x0083F0B0), offset_to_top -396, 11 entries
// vtable 0x0083F498 (vptr 0x0083F4A0), offset_to_top -524, 11 entries
// value turned towards target by step (or less, reaching the target); returns the turn made (also imported by
// ModuleMusFish)
s16 TurnAngleStep(s16* value, s16 target, s16 step); // 0x001E922C

class AcFishCommon : public ::AcObjectBase
{
public:
    AcFishCommon(); // 0x001E96A0
    // (the vtable entry 0x0057C650 is a nop that falls into ~Actor)
    // 0x001E96DC slot 0x04 (deleting dtor)
    virtual ~AcFishCommon() {} // 0x0057C650 slot 0x00
    // 0x001E96DC slot 0x04 (deleting dtor)
    SvFgName GetItem() const; // 0x00712548 slot 0x44
    void Setup(); // 0x001E928C slot 0x58
    void Cleanup(); // 0x001E92B0 slot 0x5C
    const char* GetModelPath() const; // 0x00712554 slot 0x68
    // the rotation y turned towards m_TargetPosition by the turn of m_Speed on a circle of radius; while it turns a
    // full step the body bends against the turn (at most maxBend), else it straightens with what is left of the step
    virtual void TurnToTarget(f32 radius, s16 maxBend); // 0x001E9340 slot 0x8C
    // the bend straightened by the turn of m_Speed on a circle of radius (first m_TurnBend, then m_TurnBend2)
    virtual void StraightenBend(f32 radius); // 0x001E95DC slot 0x90
    // (called by Setup / Cleanup)
    virtual void SetupFish() = 0; // slot 0x94
    virtual void CleanupFish() = 0; // slot 0x98

    // the turn of the rotation y (Angle16) when moving distance on a circle of radius
    static s16 CalcTurnAngle(f32 radius, f32 distance); // 0x001E9314
    // the direction (Angle16 of the rotation y) from m_Position to m_TargetPosition (a copy in the shared area; the
    // original inlines it into TurnToTarget)
    s16 GetTargetAngle() const; // 0x00712744
    // the local matrix of the bone of the model (copied as members) / set (with the default flags)
    void GetBoneMatrix(nn::math::MTX34* matrix, s32 bone); // 0x001E94F8
    void SetBoneMatrix(const nn::math::MTX34* matrix, s32 bone); // 0x001E9580
    // FishParam::shadowSize of the id (FISH_SHADOW_MEDIUM for no fish)
    static u8 GetShadowSize(u8 id); // 0x001E9678
    // the place functions of no fish (FISH_ID_INVALID, the last entries of two place tables): the origin, no rotation
    static bool PlaceNone2(ssys::ma::Vec3* position, math::Angle16Vec3* rotation, u8 id); // 0x001E92BC
    static bool PlaceNone(ssys::ma::Vec3* position, math::Angle16Vec3* rotation, u8 id, bool isRiver); // 0x001E92E8

    // (in the tail padding of AcObjectBase)
    u8 m_FishId;       // 0xC9 item::FishID (the argument of the process)
    bool m_IsTurnDone; // 0xCA TurnToTarget turned less than a full step (it faces the target)
    s16 m_TurnBend;    // 0xCC the bend of the body against the turn
    s16 m_TurnBend2;   // 0xCE a second bend (clamped when the first is, straightened after it)
};
ASSERT_OFFSET(AcFishCommon, m_FishId, 0xC9);
ASSERT_OFFSET(AcFishCommon, m_IsTurnDone, 0xCA);
ASSERT_OFFSET(AcFishCommon, m_TurnBend, 0xCC);
ASSERT_OFFSET(AcFishCommon, m_TurnBend2, 0xCE);
