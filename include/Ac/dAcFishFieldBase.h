#pragma once

#include "decomp.h"
#include "Ac/dAcFishCommon.h"
#include "Audio/dAudioObjInsectFish.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Resource/dResourceGetSkeletal.h"

// The base of the fish of the field (class name after the RTTI, the rest is ours): a swimming shadow of BsFishFieldMgr
// (the model is a shadow resource of the manager, scaled by the shadow size of the fish), its net state (an entry of
// BsFishFieldMgr::m_NetStates; in a network game only the console that owns it moves it), the player whose float holds
// it (ToolBank::m_FloatHandle) and its sound. AcFsFdShadow is the only derived class of the main program.
// RTTI 15AcFishFieldBase @ 0x008CBE58
// vtable 0x0083F204 (vptr 0x0083F20C), offset_to_top 0, 50 entries
// vtable 0x008F0A08 (vptr 0x008F0A10), offset_to_top 0, 50 entries
// vtable 0x0083F5B8 (vptr 0x0083F5C0), offset_to_top -208, 9 entries
// vtable 0x008F0ADC (vptr 0x008F0AE4), offset_to_top -208, 9 entries
// vtable 0x008F0B30 (vptr 0x008F0B38), offset_to_top -396, 11 entries
// vtable 0x0083F580 (vptr 0x0083F588), offset_to_top -524, 11 entries
class AcFishFieldBase : public ::AcFishCommon, public ::ResourceGetSkeletal
{
public:
    // the row of s_RodParams: the rod of the player (NAME_FISHING_ROD and other items, NAME_SILVER_ROD,
    // NAME_GOLDEN_ROD)
    enum RodKind : u8
    {
        ROD_KIND_FISHING_ROD = 0,
        ROD_KIND_SILVER_ROD = 1,
        ROD_KIND_GOLDEN_ROD = 2,
        ROD_KIND_NUM = 3,
    };
    // the columns of s_RodParams (FishParam::hookLevel - 1 and FishParam::biteLevel of the fish)
    static const u32 ROD_LEVEL_NUM = 5;
    // the parameters of a rod for a level of the fish (the names follow the code of AcFsFdShadow)
    struct RodParam
    {
        f32 range;  // 0x0 (compared squared with the squared distance to the float)
        s16 angle;  // 0x4
        u16 frames; // 0x6
    };

    AcFishFieldBase(); // 0x0027E244
    virtual ~AcFishFieldBase(); // 0x0027E2AC slot 0x00
    // 0x0027E298 slot 0x04 (deleting dtor)
    // Actor::CanCalc, and a fish of another console calls slot 0xC4 (always true then)
    virtual bool CanCalc() const; // 0x0027D9BC slot 0x20
    // the own fish shares its net state
    virtual void HandleCalcResult(oml::framework::Result result); // 0x0027DCB0 slot 0x28
    // (no model path: the model is the shadow resource that LoadFile sets)
    const char* GetModelPath() const override; // 0x0071B52C slot 0x68
    // the model scaled by the shadow scale of the fish
    void OnModelCreated() override; // 0x0027E0DC slot 0x6C
    void UpdateVisibility() override; // 0x0027DCF4 slot 0x7C
    // the swimming height, the positions, the item size, the argument (serial, net index), the view radius and the
    // sound
    void SetupFish() override; // 0x0027DA98 slot 0x94
    // slot 0xC0, the float of the holder released, the sound stopped and the fish removed from BsFishFieldMgr
    void CleanupFish() override; // 0x0027DC30 slot 0x98
    // (the slots below are named after AcFsFdShadow, which implements them; names are ours)
    // the player pulls the rod while the fish bites (AcPlayer::TryHookFish, ROD_WAIT → ROD_FALL): true when the fish is
    // hooked
    virtual bool Hook(); // 0x0027DE80 slot 0x9C
    // the hooked fish is landed (AcPlayer::TryLandFish, ROD_FALL → ROD_CATCH): true when it is done
    virtual bool Land(); // 0x0027DE54 slot 0xA0
    // the item of the caught fish (none here)
    virtual SvFgName GetCaughtItem() const; // 0x0071B590 slot 0xA4
    // the fish is at a float (it nibbles, is hooked, lets go or leaves it; BsFishFieldMgr::IsAnyFishAtFloat)
    virtual bool IsAtFloat(); // 0x0027DE4C slot 0xA8
    // this console took over the net state of the fish (BsFishFieldMgr::TakeOwnershipOfNetState)
    virtual void TakeOver(); // 0x0027E0C0 slot 0xAC
    // the net state was given back to the stage (BsFishFieldMgr::FinishRelease) by player
    virtual void GiveBack(u8 player); // 0x0027E0C4 slot 0xB0
    // the state for NetFishState::state when the fish is created
    virtual u32 GetInitialState(); // 0x0027DE5C slot 0xB4
    // (the override of ObjectResource; the path is not used) the graphics file of the model: the shadow resource of
    // BsFishFieldMgr for FishParam::shadowResource (the virtual thunk 0x0077A2FC has a copy of the body)
    bool LoadFile(const char* path) override; // 0x0027DF1C slot 0xB8
    // the setup and cleanup of the derived fish (called by SetupFish / CleanupFish)
    virtual void SetupShadow(); // 0x0027DC2C slot 0xBC
    virtual void CleanupShadow(); // 0x0027DCAC slot 0xC0
    // (CanCalc) the fish of another console follows its net state
    virtual void SyncNetState() = 0; // slot 0xC4

    // the fish is moved by this console (not a network game, or its net state is owned here)
    bool IsMyFish() const; // 0x0027D950
    // the fish belongs to another console (BsFishFieldMgr::IsOthersFish)
    bool IsOthersFish() const; // 0x0027DFE0
    // the net state of the fish (cached)
    BsFishFieldMgr::NetFishState* GetNetState(); // 0x0027D988
    // the net state written: the target position, state and m_NetDirection
    void UpdateNetState(u32 state); // 0x0027DD4C
    // (only when this console owns the net state of index)
    void RequestOwnership(netgame::PlayerNo player, u32 index); // 0x0027DF64
    void ReleaseNetState(u32 index); // 0x0027DFA8
    // the fish can be landed: the junk items (empty can, boot, old tire) only when there is room for the item around
    // the player
    bool CanLand() const; // 0x0027DA08
    // the float of player lets go of the fish (when it holds this one)
    void ClearFloatHandle(netgame::PlayerNo player); // 0x0027DFFC
    // the same for the holder, which is no player then
    void ReleaseHolder(); // 0x0027DA4C
    // the fish stops (speed 0) and its process ends unless another console owns it (in a network game the stage
    // control ends the fish of the stage)
    void StopIfControlled(); // 0x0027E03C
    // the fish stops (speed 0) and gives back its net state when this console owns it
    void ReleaseOwnNetState(); // 0x0027E150
    // s_RodParams of the rod: the range and the angle (level 1..5) / the frames (level 0..4)
    f32 GetRodRange(u32 rod, u32 level) const; // 0x0027E1E8
    s16 GetRodAngle(u32 rod, u32 level) const; // 0x0027E1CC
    u16 GetRodFrames(u32 rod, u32 level) const; // 0x0027E204

    // the entry of s_ShadowScales for a shadow size (FISH_SHADOW_MEDIUM for other values) / its z
    static const nn::math::VEC3* GetShadowScale(u8 size); // 0x0027DE64
    static f32 GetShadowLength(u8 size); // 0x0027DEF8
    // the height of a fish of the id that swims at position: below the surface by up to 6 (1.5 times the scale y)
    static f32 GetSwimHeight(const nn::math::VEC3& position, u8 id); // 0x0027DE88
    // the place function of the fish from the net states (g_FishPlaceFuncs2): the position stays, no rotation
    static void PlaceFromNet(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8 id); // 0x0027E0C8

    // the scale of the model by FishShadowSize
    static nn::math::VEC3 s_ShadowScales[8];
    // the view radius by FishShadowSize
    static const f32 s_ViewRadii[8];
    static const RodParam s_RodParams[ROD_KIND_NUM][ROD_LEVEL_NUM];

    nn::math::VEC3 m_StartPosition; // 0x100 where the fish was placed
    s32 m_BlockX;                   // 0x10C the block of the fish (AcObjectBase::FindFishUnit takes another one)
    s32 m_BlockZ;                   // 0x110
    u8 m_Unknown114;                // 0x114 (0 in SetupFish)
    u8 m_Serial;                    // 0x115 the serial of BsFishFieldMgr::ListFishEntry (bits 8..15 of the argument)
    u8 m_NetIndex;                  // 0x116 the index of the net state (bits 16..19 of the argument)
    u8 m_NetDirection;              // 0x117 NetFishState::direction (the rotation y >> 12)
    bool m_IsNetStateWritten;       // 0x118 UpdateNetState was called
    u8 m_HolderPlayer;              // 0x119 netgame::PlayerNo whose float holds the fish (PLAYER_NO_MAX: none)
    bool m_Unknown11A;              // 0x11A (BsFishFieldMgr removes the fish when it is set and its net state is free)
    AudioObjInsectFish m_Audio;     // 0x11C
    BsFishFieldMgr::NetFishState* m_pNetState; // 0x188 (GetNetState)
};
ASSERT_OFFSET(AcFishFieldBase, m_StartPosition, 0x100);
ASSERT_OFFSET(AcFishFieldBase, m_BlockX, 0x10C);
ASSERT_OFFSET(AcFishFieldBase, m_Unknown114, 0x114);
ASSERT_OFFSET(AcFishFieldBase, m_HolderPlayer, 0x119);
ASSERT_OFFSET(AcFishFieldBase, m_Audio, 0x11C);
ASSERT_OFFSET(AcFishFieldBase, m_pNetState, 0x188);
