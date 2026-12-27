#pragma once

#include "decomp.h"
#include "Ac/dAcObjectBase.h"
#include "Ac/dInsectFear.h"
#include "Audio/dAudioObjInsectFish.h"
#include "math/dAngle16.h"

// RTTI 14AcInsectCommon @ 0x008CBB28
// vtable 0x0083F950 (vptr 0x0083F958), offset_to_top 0, 40 entries
// vtable 0x0083FC38 (vptr 0x0083FC40), offset_to_top 0, 40 entries
// vtable 0x0083FF7C (vptr 0x0083FF84), offset_to_top 0, 40 entries
// vtable 0x008402C0 (vptr 0x008402C8), offset_to_top 0, 40 entries
// vtable 0x008406F0 (vptr 0x008406F8), offset_to_top 0, 40 entries
// vtable 0x008EF93C (vptr 0x008EF944), offset_to_top 0, 40 entries
// vtable 0x008EFA0C (vptr 0x008EFA14), offset_to_top -396, 11 entries
// vtable 0x0083FB14 (vptr 0x0083FB1C), offset_to_top -464, 11 entries
// vtable 0x0083FDFC (vptr 0x0083FE04), offset_to_top -468, 11 entries
// vtable 0x00840484 (vptr 0x0084048C), offset_to_top -476, 11 entries
// vtable 0x008408B4 (vptr 0x008408BC), offset_to_top -484, 11 entries
// vtable 0x00840140 (vptr 0x00840148), offset_to_top -496, 11 entries
// The base of the insects (class name after the RTTI, all other names are ours): the id of the insect (the low byte of
// the argument), its parameters from g_InsectParams (shadow, view radius, fear), the fear of the players and NPCs near
// it (InsectFear, updated before each Calc) and its sound. All insect classes of the main program are abstract; the
// insects themselves are classes of the CRO modules.
class AcInsectCommon : public ::AcObjectBase
{
public:
    AcInsectCommon(); // 0x0024F9BC
    // 0x0024FA20 slot 0x04 (deleting dtor)
    virtual ~AcInsectCommon() {} // 0x0024FA60 slot 0x00
    // 0x0024FA20 slot 0x04 (deleting dtor)
    // the fear is updated first (m_IsFearUpdated)
    virtual bool CanCalc() const; // 0x0024F7F4 slot 0x20
    SvFgName GetItem() const; // 0x007191BC slot 0x44
    // the sound follows the position
    void OnCalc(); // 0x002D5F2C slot 0x50
    // the parameters of the insect, then SetupInsect
    void Setup(); // 0x0024F8CC slot 0x58
    // CleanupInsect, then the sound stops (when the insect was initialized)
    void Cleanup(); // 0x0024F95C slot 0x5C
    // (the shadow lies at height 0)
    f32 GetShadowOffset() const; // 0x007191D0 slot 0x84
    // (only the modules override it; InsectCatcher::Catch takes no insect for which it is 1, 3 or 4; meaning unknown)
    virtual u32 vf_0x8C() = 0; // slot 0x8C
    // the insect is at the unit x, z
    virtual bool IsAtUnit(s32 x, s32 z); // 0x007191B4 slot 0x90
    // (the condition of IsAtUnit in AcInsectFieldBase; overridden only by the modules; meaning unknown)
    virtual bool vf_0x94(); // 0x007191C8 slot 0x94
    virtual void SetupInsect() = 0; // slot 0x98
    virtual void CleanupInsect() = 0; // slot 0x9C

    // the base position moves to the target position by step at most; true: it is there
    bool MoveToTarget(f32 step); // 0x0024F820
    // the target position is within the view radius (on x / z; the copy is called by the modules)
    bool IsTargetInViewRadius() const; // 0x007191DC
    // a place function of the insect tables (g_InsectPlaceFuncs): the position and rotation become 0; true
    static bool PlaceAtZero(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // 0x0024F990

    // (in the tail padding of AcObjectBase; m_ItemUnique 0: a random item, see MakeInsectItem)
    u8 m_InsectId;                 // 0xC9 item::InsectID
    InsectFear m_Fear;             // 0xCC
    bool m_IsFearUpdated;          // 0x110 CanCalc updates m_Fear (the copy of an insect of another console does not)
    f32 m_ViewRadiusSq;            // 0x114 the square of the view radius of the parameters
    f32 m_Radius;                  // 0x118 the radius of the fear (a player nearer than this, on x / z, scares it)
    u8 m_Unknown11C;               // 0x11C (not set in the main program)
    AudioObjInsectFish m_Audio;    // 0x120
};
ASSERT_OFFSET(AcInsectCommon, m_InsectId, 0xC9);
ASSERT_OFFSET(AcInsectCommon, m_Fear, 0xCC);
ASSERT_OFFSET(AcInsectCommon, m_IsFearUpdated, 0x110);
ASSERT_OFFSET(AcInsectCommon, m_Radius, 0x118);
ASSERT_OFFSET(AcInsectCommon, m_Audio, 0x120);
