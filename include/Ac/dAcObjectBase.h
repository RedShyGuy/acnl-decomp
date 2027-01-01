#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "nw/math/math_SPHERE.h"
#include "Object/dObjectResource.h"
#include "Other/dActor.h"
#include "sead/seadRandom.h"
#include "Sv/dSvFgName.h"

namespace nn {
namespace math {
struct MTX34;
} // namespace math
} // namespace nn

// The base of the fish and insect actors (class name after the RTTI, the rest is ours): an actor with a model of an
// ObjectResource that moves from a base position with a speed, is drawn on the curve of the world, culled against the
// view of the camera and has a blob shadow. The derived classes fill in the steps of the slots 0x48..0x88. The file
// also has the searches of the units for new fish and insects (static functions, used by BsFishFieldMgr,
// BsInsectFieldMgr, AcFishFieldBase and ModuleOutdoor).
// RTTI 12AcObjectBase @ 0x008CB3C0
// vtable 0x0083EF90 (vptr 0x0083EF98), offset_to_top 0, 35 entries
// vtable 0x0083F380 (vptr 0x0083F388), offset_to_top 0, 35 entries
// vtable 0x0083F85C (vptr 0x0083F864), offset_to_top 0, 35 entries
// vtable 0x0083F9FC (vptr 0x0083FA04), offset_to_top 0, 35 entries
// vtable 0x0083FCE4 (vptr 0x0083FCEC), offset_to_top 0, 35 entries
// vtable 0x00840028 (vptr 0x00840030), offset_to_top 0, 35 entries
// vtable 0x0084036C (vptr 0x00840374), offset_to_top 0, 35 entries
// vtable 0x0084079C (vptr 0x008407A4), offset_to_top 0, 35 entries
// vtable 0x0083F04C (vptr 0x0083F054), offset_to_top -396, 11 entries
// vtable 0x0083F918 (vptr 0x0083F920), offset_to_top -396, 11 entries
// vtable 0x0083FAB8 (vptr 0x0083FAC0), offset_to_top -464, 11 entries
// vtable 0x0083FDA0 (vptr 0x0083FDA8), offset_to_top -468, 11 entries
// vtable 0x00840428 (vptr 0x00840430), offset_to_top -476, 11 entries
// vtable 0x00840858 (vptr 0x00840860), offset_to_top -484, 11 entries
// vtable 0x008400E4 (vptr 0x008400EC), offset_to_top -496, 11 entries
// vtable 0x0083F43C (vptr 0x0083F444), offset_to_top -524, 11 entries
// (all are construction vtables of the derived classes: the class is abstract)
class AcObjectBase : public ::Actor, public virtual ::ObjectResource
{
public:
    // the steps of Initialize
    enum InitState
    {
        INIT_STATE_NONE = 0,
        INIT_STATE_STARTED = 1, // Setup ran, the model is not created yet
        INIT_STATE_DONE = 2,
    };

    // a test of a unit for a new fish; units: block x, block z, unit x and unit z in the block; category:
    // FishParam::category of the id (or the one chosen for the junk items)
    typedef bool (*FishUnitTest)(const s32* units, u8 id, u8 category);
    // a test of the item at a unit for a new insect (units as above)
    typedef bool (*InsectUnitTest)(const SvFgName* item, const s32* units, u8 id);

    // a sead::Random seeded at the start (by the static initializer of the file)
    struct SeededRandom : public sead::Random
    {
        SeededRandom() { init(); }
    };

    AcObjectBase(); // 0x001F55A8
    // 0x001F5654 slot 0x04 (deleting dtor)
    virtual ~AcObjectBase() {} // 0x001F5664 slot 0x00
    // 0x001F5654 slot 0x04 (deleting dtor)
    // the first frame: Setup, then (again until it exists) the model, then OnInitialized
    virtual oml::framework::Result Initialize(); // 0x001F5258 slot 0x0C
    virtual oml::framework::Result Finalize(); // 0x001F5400 slot 0x18
    virtual oml::framework::Result Calc(); // 0x001F537C slot 0x24
    virtual bool CanDraw() const; // 0x001F53EC slot 0x2C
    // the model (when visible) and the shadow (with a size)
    virtual oml::framework::Result Draw(); // 0x001F50A0 slot 0x30
    // the item of the object
    virtual SvFgName GetItem() const = 0; // slot 0x44
    // (no override in the main program; meaning unknown)
    virtual const char* vf_0x48() = 0; // slot 0x48
    // the end of Initialize
    virtual void OnInitialized(); // 0x001F4298 slot 0x4C
    // the end of Calc
    virtual void OnCalc(); // 0x001F43DC slot 0x50
    // the object is in the view (IsInViewArea)
    virtual bool IsVisible(); // 0x001F429C slot 0x54
    // the start of Initialize (before the model) / the start of Finalize
    virtual void Setup() = 0; // slot 0x58
    virtual void Cleanup() = 0; // slot 0x5C
    // the start of Calc, before Move
    virtual void PreMove(); // 0x001F5254 slot 0x60
    // the step of a frame: velocity, positions, curve, visibility and the model
    virtual void Move(); // 0x001F5128 slot 0x64
    // the graphics file of the model
    virtual const char* GetModelPath() const = 0; // slot 0x68
    // after the model is created / to set it up
    virtual void OnModelCreated(); // 0x001F5020 slot 0x6C
    virtual void SetupModel() = 0; // slot 0x70
    // the world matrix of the model: the curved position, turned by the curve and the rotation
    virtual void GetModelMatrix(nn::math::MTX34* matrix); // 0x001F5450 slot 0x74
    virtual void UpdateWorldCurve(); // 0x001F5584 slot 0x78
    virtual void UpdateVisibility(); // 0x001F4278 slot 0x7C
    // the velocity from the speed (with the acceleration) along the rotation y
    virtual void UpdateVelocity(); // 0x001F5024 slot 0x80
    // the height of the shadow above the ground position
    virtual f32 GetShadowOffset() const; // 0x00712738 slot 0x84
    virtual bool HasModel() const; // 0x001F4C88 slot 0x88

    // the height of the ground at the base position (a copy in the shared code; Move embeds it)
    f32 GetGroundHeight() const; // 0x0071272C

    // the position is in the area of the view: near a player on a curved stage (the own player: the target of the
    // camera), else in the view volume of the camera (with sphere: its center becomes curved; NULL: false)
    static bool IsInViewArea(const nn::math::VEC3_* position, const ssys::ma::Vec3* curved,
                             nw::math::SPHERE* sphere, f32 radius); // 0x001F42B0
    // the argument of the process of a fish or insect
    static u32 MakeCreateArg(u32 id, u8 serial, u8 index, s32 value3, s32 value4); // 0x001F491C
    // the argument of the process of an insect or fish in the museum: the id (ModuleMusIns and ModuleMusFish import it)
    static u32 MakeMuseumCreateArg(u32 id); // 0x001F3E8C
    // a unit for a new fish of the field that isUnit accepts (out: unit x and z), tried tries times on random blocks
    // without a fish; the acre of the block must suit the category of the fish; mode 1: the junk items (empty can,
    // boot, ...) take a random category of s_JunkCategories (else 5)
    static bool FindFishUnit(s32* unit, FishUnitTest isUnit, u8 id, u32 mode, s32 tries); // 0x001F3E94
    // the same for the sea creatures of diving: blocks near the own player without one, acres of the sea
    static bool FindDiveUnit(s32* unit, FishUnitTest isUnit, u8 id, s32 tries); // 0x001F493C
    // a unit for a new insect (ModuleOutdoor): a random block without an insect (on the island one of the four
    // blocks), away from the players, not in the view
    static bool FindInsectUnit(s32* unit, InsectUnitTest isUnit, u8 id, s32 tries); // 0x001F43E0
    // the units with food for the ants (isAntFood) and, with isFlyFood, for the flies (hasFly set); false: no food
    // for the ants
    static bool FindFoodUnits(s32* antUnit, s32* flyUnit, bool* hasFly, InsectUnitTest isAntFood,
                              InsectUnitTest isFlyFood, u8 antId, u8 flyId); // 0x001F4C90
    // an insect of the id at the unit (x, z) is in the view of the camera (useParamRadius: the radius of the insect,
    // else 16); false before BsInsectFieldMgr is initialized
    static bool IsUnitInView(const s32* unit, u8 id, bool useParamRadius); // 0x001F4F58
    // an insect (isInsect) or fish is already near position (x and z)
    static bool IsNearOtherCreature(const ssys::ma::Vec3* position, bool isInsect); // 0x00525440

    // the area around a player in which an object counts as near (IsInViewArea; BsFishFieldMgr: the area in front of
    // the player in which a sea creature starts its time)
    static f32 s_ViewAreaMinZ;
    static f32 s_ViewAreaMaxZ;
    static f32 s_ViewAreaMaxX;
    // the random numbers of the searches
    static SeededRandom s_Random;
    // the categories of the junk items for FindFishUnit with mode 1
    static const u32 s_JunkCategories[3];
    // the island blocks (x and z) of FindInsectUnit by the try
    static const u8 s_IslandBlocksX[4];
    static const u8 s_IslandBlocksZ[4];

    ssys::ma::Vec3 m_TargetPosition;      // 0x48 where the creature heads (AcFishCommon::TurnToTarget)
    ssys::ma::Vec3 m_CurvedPosition;      // 0x54 of the model and the shadow (UpdateWorldCurve)
    ssys::ma::Vec3 m_Velocity;            // 0x60 (UpdateVelocity)
    ssys::ma::Vec3 m_BasePosition;        // 0x6C moved by the velocity; m_Position = base + offset
    ssys::ma::Vec3 m_PositionOffset;      // 0x78
    math::Angle16Vec3 m_RotationOffset;   // 0x84 added to m_PrevRotation for the model
    s16 m_CurveAngle;                     // 0x8A of the curve of the world at the position
    f32 m_ShadowSize;                     // 0x8C (0: no shadow)
    f32 m_ShadowSize2;                    // 0x90
    f32 m_ShadowOpacity;                  // 0x94
    s16 m_ShadowRotateY;                  // 0x98 (graphic::PutTurnedShadow)
    f32 m_Acceleration;                   // 0x9C added to the speed each frame
    f32 m_GroundHeight;                   // 0xA0 at the base position
    f32 m_ViewRadius;                     // 0xA4 of IsVisible
    bool m_IsVisible;                     // 0xA8
    nw::math::SPHERE m_ViewSphere;        // 0xAC of IsVisible
    f32 m_Sin;                            // 0xBC of the rotation y
    f32 m_Cos;                            // 0xC0
    u16 m_ItemUnique;                     // 0xC4 SvFgName::SetUnique of the item
    InitState m_InitState;                // 0xC6
    bool m_IsResetOffsets;                // 0xC7 the offsets become 0 at the start of each Calc
    bool m_IsUpdateFramesHidden;          // 0xC8 the animations go on while it is not visible
};
ASSERT_OFFSET(AcObjectBase, m_CurvedPosition, 0x54);
ASSERT_OFFSET(AcObjectBase, m_CurveAngle, 0x8A);
ASSERT_OFFSET(AcObjectBase, m_ShadowRotateY, 0x98);
ASSERT_OFFSET(AcObjectBase, m_ViewSphere, 0xAC);
ASSERT_OFFSET(AcObjectBase, m_ItemUnique, 0xC4);
ASSERT_OFFSET(AcObjectBase, m_IsUpdateFramesHidden, 0xC8);
