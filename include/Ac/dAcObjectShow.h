#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Audio/dAudioObjInsectFish.h"
#include "g3d/dResourceLoader.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "Other/dActor.h"
#include "Other/dSeadParticleHandle.h"
#include "Resource/dResourceGetSklMat.h"
#include "Sv/dSvFgName.h"

// The item that a player shows (BsShowMgr, one per player: a fish, a sea creature or an insect in the hand, its model
// from the insect / fish table; other items as an ObjectOther of fgobj). Class name after the RTTI, all other names are
// ours.
// RTTI 12AcObjectShow @ 0x008CB3E0
// vtable 0x008ED2C4 (vptr 0x008ED2CC), offset_to_top 0, 19 entries
// vtable 0x008ED31C (vptr 0x008ED324), offset_to_top -72, 9 entries
// vtable 0x008ED370 (vptr 0x008ED378), offset_to_top -852, 11 entries
// (the VTT 0x008ED3A4; the virtual thunks of the virtual base ObjectResource: 0x0077966C/0x0077964C destructors,
// 0x00779E64 Destroy, 0x0077A274 LoadFile with a copy of the body)
class AcObjectShow : public ::Actor, public ::ResourceGetSklMat
{
public:
    AcObjectShow(); // 0x001F7958
    // (both entries call the body with the VTT argument at 0x001F7A9C; GCC writes it as the base-object destructor)
    virtual ~AcObjectShow(); // 0x001F7A8C slot 0x00
    // 0x001F7A78 slot 0x04 (deleting dtor)
    // 0x00778B0C (thunk)
    // 0x00778AF4 (deleting thunk)
    oml::framework::Result Initialize() override; // 0x001F778C slot 0x0C
    oml::framework::Result Finalize() override; // 0x001F790C slot 0x18
    oml::framework::Result Calc() override; // 0x001F7820 slot 0x24
    oml::framework::Result Draw() override; // 0x001F7638 slot 0x30
    // (the override of ObjectResource) the graphics file into m_ResourceLoader on the heap of the resource
    bool LoadFile(const char* path) override; // 0x001F6494 slot 0x44
    // (the override of ObjectResource) the model is destroyed and the file unloaded
    void Destroy() override; // 0x002F71F4 slot 0x48
    // 0x00778ADC (thunk)

    // (BsShowMgr) the caught item (a fish or an insect) appears at position (the float of the rod; m_StartPosition) and
    // is reeled in to the hand (STATE_REEL_IN) with offset, scaled, turned about x by rotation (the parameters from
    // Insect/InsectFishShowParam.bin); the splash at the start
    void Show(const SvFgName* item, const nn::math::VEC3* position, s16 rotation, f32 scale,
              const nn::math::VEC3* offset); // 0x001F6E00
    // (BsShowMgr) the item (a fish, a sea creature or an insect) in front of the sub camera with the parameters of
    // BookParameterAccess, in the sub scene, with its "book" animation if the file has one (false: no camera or another
    // kind of item)
    bool ShowInBook(const SvFgName* item); // 0x001F5668
    // the item in the hand at position (rotation: ShowParam::rotationY; rotationY counts if hasRotation); a fish
    // struggles in the hand after 20 frames
    bool ShowAt(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale, s32 rotation,
                s32 rotationY, bool hasRotation); // 0x001F5BDC
    // the position of the shown item (NULL: none; *value: m_IsLanded in the states 4 and 5)
    const nn::math::VEC3* GetShownPosition(u8* value); // 0x001F6418
    // the item is let go at position (a fish, a sea creature or their eggs / an insect)
    void ReleaseFish(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* target,
                     bool isFishShown); // 0x001F68B0
    // the insect is let go: it is created as a field actor at position (m_CreatePosition) with the model of the item
    // (SetupInsect; false: the same item is already pending)
    bool ReleaseInsect(const SvFgName* item, const nn::math::VEC3* position); // 0x001F7490

    // a fish, an insect, a snow crystal, a feather, an amulet or a smp item: the model of this actor (PlaceModel);
    // other items: an ObjectOther of fgobj (DRAW_OTHER)
    bool PlaceItem(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale,
                   s32 rotation); // 0x001F5D08
    // (the next item becomes m_Item) the sound object with the size scale of a new creature of m_Id
    void StartItemSound(); // 0x001F5DD8
    // (Calc) one frame of m_State
    void UpdateState(); // 0x001F5EAC
    // the model of item (it becomes m_NextItem; the same item keeps a loaded model): false while something is drawn
    // this frame, or while the model of the last item is still drawn (its insect is stopped); the second argument is
    // not used (ShowInBook passes false, PlaceModel true)
    DECOMP_NOINLINE bool SetupModel(const SvFgName* item, bool unused); // 0x001F6514
    // the shadow of the fish (Fish/sdw_fish.bcres, scaled by its shadow size) on the water in front of m_ShownPosition;
    // m_NextItem becomes NAME_EMPTY_CAN and m_ShowItem empty (true: nothing to show or done)
    DECOMP_NOINLINE bool ShowShadow(); // 0x001F66F4
    // (STATE_IN_HAND) m_ShowItem at the left hand of the player
    DECOMP_NOINLINE void ShowInHand(); // 0x001F6F1C
    // (an insect) the insect actor of m_Id at m_CreatePosition, turned like the player, on the heap of the resource;
    // it gets the unique of m_NextItem and m_ResourceLoader (AcInsectFieldBase::vf_0xA4) and is linked to m_Link
    void CreateInsect(); // 0x001F6FD0 (name is ours)
    // the model of item (SetupModel) in the scene at position (on the curve of the world), turned about y by
    // m_Rotation.y and about x by rotation, scaled, with its animation (false: the model cannot be set up)
    bool PlaceModel(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale,
                    s32 rotation); // 0x001F7114 (name is ours)
    // a new item with the model drawn (or the model no longer drawn): the sound of m_Item stops (isRestart: and
    // StartItemSound starts the one of m_NextItem)
    void UpdateItemSound(bool isRestart); // 0x001F7284
    // the splash of the item at position (by the shadow size of the fish; its drops end in the water)
    void StartSplash(const nn::math::VEC3* position); // 0x001F736C (name is ours)
    // (ReleaseInsect) m_NextItem becomes item (a new model: the old one is destroyed); the model is loaded and the
    // insect created now, or by Calc when the old model is still drawn (m_IsInsectPending)
    DECOMP_NOINLINE bool SetupInsect(const SvFgName* item); // 0x001F74BC (name is ours)
    // the particle callback of StartSplash: SeadParticle::LandCallback with PARTICLE_CG_WATER in the water
    static void SplashLandCallback(sead::ptcl::EmitterInstance* emitter,
                                   sead::ptcl::PtclInstance* ptcl); // 0x001F7628 (name is ours)

    // the position of the model in front of the sub camera in the encyclopedia (plus BookParameterAccess::Entry::offset)
    static nn::math::VEC3 s_BookPosition;

    // m_DrawKind
    // m_State (names are ours)
    enum State : u8
    {
        STATE_NONE = 0,
        STATE_REEL_IN = 1,     // from the float of the rod to the left hand on an arc
        STATE_REEL_IN_END = 2, // m_HandOffsetZ goes to 0
        STATE_IN_HAND = 3,     // at the left hand (ShowInHand)
        STATE_RELEASE = 4,     // thrown (ReleaseFish) towards m_TargetPosition until it lands
        STATE_SHADOW = 5,      // the shadow of the fish fades out (ShowShadow)
    };

    enum DrawKind : u8
    {
        DRAW_NONE = 0,
        DRAW_SCENE = 1,     // the model in the scene (ResourceGetSkeletal::AddToScene)
        DRAW_SUB_SCENE = 2, // the model in the sub scene (ResourceGetSkeletal::AddToSubScene)
        DRAW_OTHER = 3,     // an ObjectOther of fgobj shows the item
    };

    g3d::ResourceLoader m_ResourceLoader; // 0x098 the model file (LoadFile)
    nn::math::MTX34 m_Matrix;             // 0x1A0 of the model
    nn::math::VEC3_ m_CreatePosition;     // 0x1D0 where CreateInsect creates the insect (ReleaseInsect)
    nn::math::VEC3_ m_ViewCenter;         // 0x1DC the translation of m_Matrix (the center of the view sphere)
    nn::math::VEC3_ m_ShowScale;          // 0x1E8 the scale of m_ShowItem (PlaceItem)
    nn::math::VEC3_ m_HandOffset;         // 0x1F4 added to the position at the hand
    u8 m_IsInsect;                        // 0x200 m_Id is an item::InsectID (else an item::FishID)
    u32 m_Id;                             // 0x204
    SvFgName m_NextItem;                  // 0x208 (StartItemSound makes it m_Item)
    SvFgName m_Item;                      // 0x20C
    nn::math::VEC3_ m_ShownPosition;      // 0x210
    nn::math::VEC3_ m_StartPosition;      // 0x21C where Show starts STATE_REEL_IN; ReleaseFish without a target throws here
    nn::math::VEC3_ m_TargetPosition;     // 0x228 where ReleaseFish throws to
    SvFgName m_ShowItem;                  // 0x234 the item that the states show (PlaceItem)
    f32 m_HandOffsetZ;                    // 0x238 added to z at the hand
    f32 m_VelocityY;                      // 0x23C (STATE_RELEASE)
    f32 m_SpeedXZ;                        // 0x240 (STATE_RELEASE) towards m_TargetPosition
    f32 m_Gravity;                        // 0x244 (STATE_RELEASE) added to m_VelocityY
    u8 m_State;                           // 0x248 State
    u8 m_DrawKind;                        // 0x249 DrawKind of this frame (Draw clears it)
    u8 m_PrevDrawKind;                    // 0x24A of the last frame
    s32 m_Alpha;                          // 0x24C of the shadow (STATE_SHADOW)
    u8 m_IsDrawn;                         // 0x250 the model was drawn in the last frame
    u8 m_IsInsectPending;                 // 0x251 (SetupInsect) the model of the field insect is loaded and the insect
                                          // created by Calc
    u8 m_IsModelLoaded;                   // 0x252
    u8 m_IsLanded;                        // 0x253 the thrown item landed at m_TargetPosition (STATE_RELEASE)
    u8 m_IsHighThrow;                     // 0x254 (ReleaseFish) a higher throw: the player swims, holds a fish or a
                                          // sea creature and lets a sea creature go (PlaceModel keeps its animation)
    u8 m_Player;                          // 0x255 the argument of the process (the player that shows the item)
    AcInsectFieldBase::Link m_Link;       // 0x258 the insect (BsShowMgr)
    AudioObjInsectFish m_Audio;           // 0x260 of the shown creature
    AudioObjInsectFish m_Audio2;          // 0x2CC (started with no creature)
    SeadParticleHandle m_Particle;        // 0x338
    u16 m_StruggleTimer;                  // 0x350 the frames until a fish struggles in the hand (ShowAt)
    s16 m_Unknown352;                     // 0x352 the rotation of PlaceItem in the hand
};
ASSERT_OFFSET(AcObjectShow, m_ResourceLoader, 0x98);
ASSERT_OFFSET(AcObjectShow, m_Matrix, 0x1A0);
ASSERT_OFFSET(AcObjectShow, m_ViewCenter, 0x1DC);
ASSERT_OFFSET(AcObjectShow, m_IsInsect, 0x200);
ASSERT_OFFSET(AcObjectShow, m_Item, 0x20C);
ASSERT_OFFSET(AcObjectShow, m_ShowScale, 0x1E8);
ASSERT_OFFSET(AcObjectShow, m_TargetPosition, 0x228);
ASSERT_OFFSET(AcObjectShow, m_ShowItem, 0x234);
ASSERT_OFFSET(AcObjectShow, m_Gravity, 0x244);
ASSERT_OFFSET(AcObjectShow, m_State, 0x248);
ASSERT_OFFSET(AcObjectShow, m_Player, 0x255);
ASSERT_OFFSET(AcObjectShow, m_Link, 0x258);
ASSERT_OFFSET(AcObjectShow, m_Audio, 0x260);
ASSERT_OFFSET(AcObjectShow, m_Audio2, 0x2CC);
ASSERT_OFFSET(AcObjectShow, m_Particle, 0x338);
ASSERT_OFFSET(AcObjectShow, m_StruggleTimer, 0x350);
