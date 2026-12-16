#pragma once

#include "decomp.h"
#include "Ac/dAcInsectCommon.h"
#include "Ac/dAcInsectCatcher.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Vector3.h"

class SvFgName;
namespace g3d {
class ResourceLoader;
}

// the parameters of the escape of the insects of the field (Insect/InsectFieldParameter.bin at 0x888, set by
// BsShowMgr::Initialize; names are ours)
struct InsectEscapeParam
{
    u8 _unk00[0x10];
    f32 speedFast;          // 0x10 the speed of a fast escape (AcInsectFieldBase::StartEscape)
    f32 speed;              // 0x14 of a normal one
    f32 dropAcceleration;   // 0x18 added to the fall speed (UpdateDropAway)
    f32 dropMaxSpeed;       // 0x1C the fall speed is at least this (negative: down)
    s16 escapeTurn;         // 0x20 the turn away from the threat (GetEscapeTurn)
    s16 flyAwayPitch;       // 0x22 the pitch the insect turns to when it flies away (UpdateFlyAway)
    s16 flyAwayPitchStep;   // 0x24
    u8 _unk26[2];
    u16 escapeFrames;       // 0x28 how long the escape lasts
    u16 fadeStartFrames;    // 0x2A after this many frames of the escape it fades out (GetEscapeFadeRatio)
};
ASSERT_OFFSET(InsectEscapeParam, fadeStartFrames, 0x2A);

extern const InsectEscapeParam* g_pInsectEscapeParam;

// RTTI 17AcInsectFieldBase @ 0x008CC418
// vtable 0x0083FB4C (vptr 0x0083FB54), offset_to_top 0, 56 entries
// vtable 0x0083FE90 (vptr 0x0083FE98), offset_to_top 0, 56 entries
// vtable 0x008401D4 (vptr 0x008401DC), offset_to_top 0, 56 entries
// vtable 0x00840604 (vptr 0x0084060C), offset_to_top 0, 56 entries
// vtable 0x008F2EE8 (vptr 0x008F2EF0), offset_to_top 0, 56 entries
// vtable 0x008F2FF8 (vptr 0x008F3000), offset_to_top -464, 11 entries
// vtable 0x0083FE58 (vptr 0x0083FE60), offset_to_top -468, 11 entries
// vtable 0x008404E0 (vptr 0x008404E8), offset_to_top -476, 11 entries
// vtable 0x00840910 (vptr 0x00840918), offset_to_top -484, 11 entries
// vtable 0x0084019C (vptr 0x008401A4), offset_to_top -496, 11 entries
// An insect of the field (class name after the RTTI, all other names are ours): an entry of BsInsectFieldMgr with its
// serial and net state (the stage control moves it, the copies on the other consoles follow the net state), the ground
// under it, its escape from a threat (InsectFear), its unit and the slots of BsShowMgr (an insect caught with the net
// is shown by the player). Bit 20 of the argument makes an insect without a model that is not in the net game (the
// shown insect in the hand of a player).
class AcInsectFieldBase : public ::AcInsectCommon
{
public:
    // m_State: the showing of BsShowMgr
    enum State : u8
    {
        STATE_FREE = 0,           // it moves on the field (only then it is calculated and drawn)
        STATE_SHOW_REQUESTED = 1, // caught with the net (InsectCatcher::Catch), the showing waits for the host
        STATE_SHOWN = 2,          // a player shows it (also the copy of a shown insect of another console)
        STATE_LEAVING = 3,        // a copy of another console that waits until the stage control stops it (Leave)
    };
    // m_Flags (the other bits are unknown)
    enum Flag : u32
    {
        FLAG_TEST_WATER = 1 << 1, // UpdateGround tests for water
    };

    AcInsectFieldBase(); // 0x002C413C
    // (both entries call the body with the VTT argument at 0x002C41B8, which GCC writes as the base-object destructor;
    // check.py does not compare that variant)
    virtual ~AcInsectFieldBase(); // 0x002C41A8 slot 0x00
    // 0x002C4194 slot 0x04 (deleting dtor)
    // false unless STATE_FREE (a copy of another console follows its net state: SyncNetState)
    virtual bool CanCalc() const; // 0x002C2E7C slot 0x20
    // the stage control shares the net state; a catchable insect enters the collision world of the net
    virtual void HandleCalcResult(oml::framework::Result); // 0x002C335C slot 0x28
    virtual bool CanDraw() const; // 0x002C40EC slot 0x2C
    // the sound started (bit 20 of the argument: it ignores the master volume)
    void OnInitialized() override; // 0x002D5EF0 slot 0x4C
    // AcObjectBase::Move with the ground of UpdateGround
    void Move() override; // 0x002C3F48 slot 0x64
    const char* GetModelPath() const override; // 0x002AC8E8 slot 0x68
    void UpdateWorldCurve() override; // 0x002C4118 slot 0x78
    // an insect out of view for m_InvisibleFramesLimit frames is stopped by the stage control
    void UpdateVisibility() override; // 0x002C341C slot 0x7C
    // the speed along the rotation (with the pitch m_PrevRotation.x in three dimensions)
    void UpdateVelocity() override; // 0x002C3E4C slot 0x80
    f32 GetShadowOffset() const override; // 0x0071F89C slot 0x84
    bool HasModel() const override; // 0x002C3CE4 slot 0x88
    // vf_0x94 and the unit of the insect is x, z
    bool IsAtUnit(s32 x, s32 z) override; // 0x0071F7CC slot 0x90
    void SetupInsect() override; // 0x002C3070 slot 0x98
    void CleanupInsect() override; // 0x002C3284 slot 0x9C
    // (Stop; meaning of the slot unknown)
    virtual void vf_0xA0(); // 0x002C4114 slot 0xA0
    // (AcObjectShow::CreateInsect passes its resource loader (the model of the released insect) to the new insect; the
    // base ignores it and stops: a nop that falls into Stop; the overrides of the modules are not known yet)
    virtual void vf_0xA4(g3d::ResourceLoader* loader); // 0x00521750 slot 0xA4
    // the insect goes away (BsInsectFieldMgr: weather it does not like, events; HoldAt; only the modules do something)
    virtual void GoAway(); // 0x002C2F3C slot 0xA8
    // m_State changed (BsShowMgr, InsectCatcher::Catch)
    virtual void OnStateChanged(); // 0x002C3DE4 slot 0xAC
    // a player came near at position (BsInsectFieldMgr)
    virtual void OnPlayerNear(const nn::math::VEC3* position, u8 player); // 0x002C3F44 slot 0xB0
    // the value for BsInsectFieldMgr::NetInsectState::state
    virtual u32 GetNetStateValue(); // 0x002C3A8C slot 0xB4
    // BsInsectFieldMgr stops the insect when its net state was cleared
    virtual bool IsRemovedWithNetState(); // 0x002C3B1C slot 0xB8
    // the height of the center of its collision above the position (HandleCalcResult)
    virtual f32 GetCollisionHeight(); // 0x002C3F14 slot 0xBC
    // BsInsectFieldMgr::RequestResource of the insect; false: not loaded yet
    virtual bool RequestResource(const char* path); // 0x002C3340 slot 0xC0
    // (the override of ObjectResource: the resource of BsInsectFieldMgr; nothing without a model)
    bool LoadFile(const char* path) override; // 0x002C3C10 slot 0xC4
    // the position on the ground (water: SplashDown and it leaves); true: it reached the ground
    virtual bool UpdateGround(); // 0x002C3758 slot 0xC8
    // the height of the field at the position
    virtual f32 GetFieldHeight(); // 0x002C3F3C slot 0xCC
    virtual void OnSetup(); // 0x002C3280 slot 0xD0
    virtual void OnCleanup(); // 0x002C3320 slot 0xD4
    // it falls into water (once: the sound; each time the splash)
    virtual void SplashDown(); // 0x002C3A98 slot 0xD8
    // a copy of another console follows its net state
    virtual void SyncNetState(); // 0x002C3A94 slot 0xDC

    struct Link;

    // the net state of the insect (cached)
    BsInsectFieldMgr::NetInsectState* GetNetState()
    {
        if (m_pNetState == NULL) {
            m_pNetState = &BsInsectFieldMgr::s_pInstance->m_NetInsectStates[m_NetIndex];
        }
        return m_pNetState;
    }
    // this console moves the insect: not in the net game or the stage control (the copies follow the net state)
    static bool IsControlledHere()
    {
        return !netgame::IsMultiPlayerEntry() || netgame::IsStageControlEntry();
    }

    // (the kind of an item for the insects of the modules: 0 none, 1, 2 (ids 112-123), 4 (fg kind 6); meanings unknown)
    static u32 Func2C3494(const SvFgName* item); // 0x002C3494
    // the escape starts (keepDirection: on, else away from the threat; fast: the fast speed)
    void StartEscape(bool keepDirection, bool fast); // 0x002C34D8
    void LeaveLink(Link* link); // 0x002C35A0
    void EnterLink(Link* link); // 0x002C3324
    // (the stage control) the target position and value into the net state
    void WriteNetState(u32 value); // 0x002C35F8
    // the stage control stops it, a copy of another console waits for that (STATE_LEAVING)
    void Leave(); // 0x002C3704
    // the escape upwards (the pitch turns to flyAwayPitch); at the end it leaves
    void UpdateFlyAway(); // 0x002C39D8
    // the escape downwards (it falls until the ground); at the end it leaves
    void UpdateDropAway(); // 0x002C3B24
    // 1 until fadeStartFrames of the escape, then down to 0 at its end
    f32 GetEscapeFadeRatio() const; // 0x002C3C6C
    // the shadow fades by ratio / escapeFrames; true: it is gone
    bool FadeOutShadow(f32 ratio); // 0x002C3CF8
    // the insect is put at position (BsShowMgr: the left hand of the player that shows it)
    void HoldAt(const nn::math::VEC3* position); // 0x002C3D24
    // a place function of the net tables (g_InsectNetPlaceFuncs, INSECT_ID_INVALID): the height and the rotation become 0
    static void PlaceAtNetPosition(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // 0x002C3DE8
    // the turn away from the threat (0 when nothing is near)
    s16 GetEscapeTurn() const; // 0x002C3E08
    // the catcher lets go of the insect
    void ReleaseCatcher(); // 0x002C3F20
    // speed, faster with the distance to the target beyond radius (at most 3; the copy is called by the modules)
    f32 GetSpeedToTarget(f32 speed, f32 radius) const; // 0x0071F818
    // the angle away from the threat (always or when it is near, else the current rotation)
    s16 GetEscapeAngle(bool always) const; // 0x0071F8AC

    // the frames out of view after which an insect goes (on the island BsInsectFieldMgr::Func2ACB9C), less a random
    // part of up to 600
    static const s32 INVISIBLE_FRAMES_LIMIT;
    // the view radius of the insects (AcObjectBase::m_ViewRadius)
    static const f32 VIEW_RADIUS;

    u8 m_Serial;                   // 0x18C the serial of BsInsectFieldMgr::ListInsectEntry (bits 8-15 of the argument)
    u8 m_NetIndex;                 // 0x18D the index of its net state (bits 16-19)
    u8 m_Unknown18E;               // 0x18E (into NetInsectState::_unk42; meaning unknown)
    u32 m_Flags;                   // 0x190 Flag
    s32 m_UnitX;                   // 0x194 the unit of the ground (UpdateGround)
    s32 m_UnitZ;                   // 0x198
    u8 m_Unknown19C;               // 0x19C (a copy of another console also lands on special ground; meaning unknown)
    bool m_IsSplashed;             // 0x19D SplashDown played its sound
    u16 m_EscapeFrames;            // 0x19E left of the escape
    f32 m_FallSpeed;               // 0x1A0 (UpdateDropAway)
    f32 m_SizeScale;               // 0x1A4 the size of the insect for its sound
    u8 m_Unknown1A8;               // 0x1A8
    BsInsectFieldMgr::NetInsectState* m_pNetState; // 0x1AC (GetNetState)
    Link* m_pLinks;                // 0x1B0 the links that the insect entered (EnterLink)
    InsectCatcher* m_pCatcher;     // 0x1B4 the catcher that holds the insect (InsectCatcher::Catch)
    s32 m_InvisibleFrames;         // 0x1B8 out of view
    s32 m_InvisibleFramesLimit;    // 0x1BC
    s32 m_BlockX;                  // 0x1C0 the block of the insect (AcObjectBase::FindInsectUnit takes another one)
    s32 m_BlockZ;                  // 0x1C4
    State m_State;                 // 0x1C8
    bool m_IsCatchable;            // 0x1C9 it enters the collision world (HandleCalcResult)
    bool m_IsEscaping;             // 0x1CA
    bool m_IsWithoutModel;         // 0x1CB bit 20 of the argument: no model, not in the net game, always calculated
    bool m_IsHeld;                 // 0x1CC in the hand of a player (HoldAt)
    bool m_IsOnGround;             // 0x1CD
    u8 m_Unknown1CE;               // 0x1CE
    // (0x1CF: the tail padding, AcInsectFieldFly uses it)

    // a slot that the insect enters itself into while it is shown (BsShowMgr keeps one per player)
    struct Link
    {
        DECOMP_NOINLINE Link() : pInsect(NULL), pNext(NULL) {} // 0x002C40BC
        DECOMP_NOINLINE ~Link(); // 0x002C40CC

        AcInsectFieldBase* pInsect; // 0x0
        Link* pNext;                // 0x4 the next link of the insect
    };
};
ASSERT_OFFSET(AcInsectFieldBase, m_Flags, 0x190);
ASSERT_OFFSET(AcInsectFieldBase, m_pNetState, 0x1AC);
ASSERT_OFFSET(AcInsectFieldBase, m_BlockX, 0x1C0);
ASSERT_OFFSET(AcInsectFieldBase, m_Unknown1CE, 0x1CE);
