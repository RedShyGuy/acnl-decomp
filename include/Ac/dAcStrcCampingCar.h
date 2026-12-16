#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Audio/dAudioObj1.h"
#include "Bs/dBsStrcMgr.h"
#include "Utl/dUtlBase.h"
#include "g3d/dSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "mutil/dResourceLoaderMgr.h"
#include "nw/math/math_SPHERE.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nw {
namespace gfx {
namespace res {
struct ResMaterialData;
}
} // namespace gfx
} // namespace nw

// The camping cars of the campground (structures STRUCTURE_CAMPING_CAR_1/2; class name after the RTTI, all other names are
// ours): the model "Strc/sobj/sobj_RVcarNN" (NN = the model of the camping car info of ScStage, 0 or 1) with the texture
// "Strc/RVcarTex/RVcarNN_MM", the animations of the door (in/out) and of the engine, the shadow and the fading between day and
// night; the door opens through vf_0x7C, a sound plays through StartHonk, and the second camping car can start with a running
// engine (the town flag SvTownFlags::unk_0xF_1, cleared then). Factory 0x007EFFDC.
// RTTI 16AcStrcCampingCar @ 0x008CC19C
// vtable 0x008F21BC (vptr 0x008F21C4), offset_to_top 0, 60 entries
class AcStrcCampingCar : public ::UtlBase<AcStrc>
{
public:
    // m_State
    enum State : u8
    {
        STATE_IDLE = 0,   // nothing (the door may open)
        STATE_SOUND = 1,  // plays m_SoundId once, then STATE_IDLE
        STATE_ENGINE = 2, // the engine animation runs with SE_OBJ_CAMPINGCAR_STOPPING_LOOP until it stops
        STATE_NUM = 3,
    };
    // m_Flags
    enum Flag : u8
    {
        FLAG_HIDDEN = 1 << 0,    // outside the view volume: not drawn
        FLAG_UNKNOWN_1 = 1 << 1, // STATE_ENGINE ends without the stop sound after m_Timer (set while Func566AD0)
        FLAG_DOOR = 1 << 2,      // the door is moving: SE_OBJ_CAMPINGCAR_CLOSE at frame 35
    };
    // the functions of a state (begin, every frame, end)
    struct StateFuncs
    {
        void (AcStrcCampingCar::*begin)();
        void (AcStrcCampingCar::*calc)();
        void (AcStrcCampingCar::*end)();
    };
    // the values of the file (made by the static initializer 0x0079BB08)
    struct Param
    {
        f32 unknown; // 0x0 a fifth of a unit, as a whole number (6); unused
        f32 reach;   // 0x4 the reach of the demo actor (a unit)
    };

    AcStrcCampingCar(); // 0x002AA0A0
    ~AcStrcCampingCar() override; // 0x002AA228 slot 0x00
    // 0x002AA1A8 slot 0x04 (deleting dtor)
    oml::framework::Result Calc() override; // 0x002A9DF4 slot 0x24
    oml::framework::Result Draw() override; // 0x002A9DD0 slot 0x30
    // true while nothing happens
    bool vf_0x48(DemoActor* actor) override { return m_State == STATE_IDLE; } // 0x0071D80C slot 0x48
    // the door animation (a: in, else out) and SE_OBJ_CAMPINGCAR_OPEN
    void vf_0x7C(u32 a, u32 b) override; // 0x002A9A6C slot 0x7C
    bool vf_0x80() override; // 0x002A9A5C slot 0x80
    void vf_0xC8(InfoC8* out) override; // 0x002A9CF4 slot 0xC8
    void vf_0xCC(InfoCC* out) override; // 0x002A9DB4 slot 0xCC
    // (AcPlayer::ApplySvAutocampHonk) when initialized and idle: plays the sound in STATE_SOUND
    void StartHonk(u32 soundId); // 0x002A9860
    bool StartInitialize() override; // 0x002A9698 slot 0xD8
    oml::framework::Result UpdateInitialize() override; // 0x002A93E8 slot 0xDC
    bool EndInitialize() override; // 0x002A8B70 slot 0xE0
    bool StartFinalize() override; // 0x002A99A4 slot 0xE4
    oml::framework::Result UpdateFinalize() override; // 0x002A98AC slot 0xE8
    bool EndFinalize() override; // 0x002A988C slot 0xEC

    DECOMP_NOINLINE void ChangeState(u8 state); // 0x002A99B4
    void BeginIdle(); // 0x002A9CF0
    void CalcIdle(); // 0x002A9A58
    void EndIdle(); // 0x002A9A68
    void BeginSound(); // 0x002A9CD8
    void CalcSound(); // 0x002A99AC
    void EndSound(); // 0x002A9A64
    void BeginEngine(); // 0x002A9D34
    void CalcEngine(); // 0x002A9B18
    void EndEngine(); // 0x002A9C94

    // the fading between day and night and the shadow (in EndInitialize and Calc)
    inline void UpdateLight();

    static const StateFuncs s_StateFuncs[STATE_NUM];
    static Param s_Param;

    ssys::ma::HeapAllocator m_Allocator;                           // 0x08C "AcStrcCampingCar::Allocator"
    mutil::BaseResourceMgr<g3d::ResourceLoader, 4u> m_ResourceMgr; // 0x094
    mutil::ResourceKey m_ModelKey;                                 // 0x530
    mutil::ResourceKey m_TextureKey;                               // 0x538
    g3d::SkeletalModel m_Model;                                    // 0x540
    g3d::SkeletalAnim m_Anim;                                      // 0x54C
    const void* m_pDoorInAnim;                                     // 0x564 "RVcar_door_in"
    const void* m_pDoorOutAnim;                                    // 0x568 "RVcar_door_out"
    const void* m_pEngineAnim;                                     // 0x56C "RVcar_engine"
    nw::gfx::res::ResMaterialData* m_pShadowMaterial;              // 0x570 "m_shadow"
    nw::gfx::res::ResMaterialData* m_pBodyMaterial;                // 0x574 "m_b"
    StrcDayNight m_DayNight;                                       // 0x578
    u8 m_ModelIndex;                                               // 0x594
    u32 m_TextureIndex;                                            // 0x598
    u8 m_State;                                                    // 0x59C State
    AudioObj1 m_Sound;                                             // 0x5A0
    AudioObj1 m_DoorSound;                                         // 0x600
    s32 m_SoundId;                                                 // 0x660 for STATE_SOUND (-1: none)
    s32 m_Timer;                                                   // 0x664
    s32 m_TimerEnd;                                                // 0x668
    s32 m_EngineTimer;                                             // 0x66C
    s32 m_EngineTimerEnd;                                          // 0x670
    s32 m_DoorTimer;                                               // 0x674 (only set)
    s32 m_DoorTimerEnd;                                            // 0x678 (only set)
    u8 m_Flags;                                                    // 0x67C Flag
    nw::math::SPHERE m_ViewSphere;                                 // 0x680 for the view volume (before the world curve)
};
ASSERT_OFFSET(AcStrcCampingCar, m_Allocator, 0x8C);
ASSERT_OFFSET(AcStrcCampingCar, m_ResourceMgr, 0x94);
ASSERT_OFFSET(AcStrcCampingCar, m_ModelKey, 0x530);
ASSERT_OFFSET(AcStrcCampingCar, m_Model, 0x540);
ASSERT_OFFSET(AcStrcCampingCar, m_Anim, 0x54C);
ASSERT_OFFSET(AcStrcCampingCar, m_DayNight, 0x578);
ASSERT_OFFSET(AcStrcCampingCar, m_State, 0x59C);
ASSERT_OFFSET(AcStrcCampingCar, m_Sound, 0x5A0);
ASSERT_OFFSET(AcStrcCampingCar, m_DoorSound, 0x600);
ASSERT_OFFSET(AcStrcCampingCar, m_SoundId, 0x660);
ASSERT_OFFSET(AcStrcCampingCar, m_Flags, 0x67C);
ASSERT_OFFSET(AcStrcCampingCar, m_ViewSphere, 0x680);
ASSERT_SIZE(AcStrcCampingCar, 0x690);
