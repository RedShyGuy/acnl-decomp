#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"
#include "nnmfolw/dFollower.h"

class NpcModelBase;
class NpcModel;
class NpcSpTalkRecept;

// The base of the special NPCs: they can follow the player (m_Follower), wander around their place (StartWander/
// UpdateWander), turn back to their angle after a talk (SetReturnAngle) and appear with the model "gst" and the name
// of Wisp (STR_SPNPC_NAME_WISP), with two effects at the model (m_IsGst). Class name after the RTTI, all other names
// are ours.
// RTTI 7AcNpcSp @ 0x008CD33C
// vtable 0x008F8D00 (vptr 0x008F8D08), offset_to_top 0, 89 entries
class AcNpcSp : public ::AcNpc
{
public:
    class AcNpcSpHioNode;

    // the parameters of the wandering and of the model "gst" (0x0094EAC8; the static initializer 0x00785A2C of several
    // files sets the floats)
    struct Params
    {
        u32 maxStuckFrames;   // 0x00 the NPC stops when it has been stuck longer
        u32 maxMoveFrames;    // 0x04 the NPC stops when it has moved longer (AcNpc::m_MoveFrames)
        s32 waitChance;       // 0x08 a new goal when a random number below 100 is above it, else the NPC waits
        const char* tailBone; // 0x0C ("tail2")
        f32 unknown10;        // 0x10 (FdInfo::UNIT_WORLD_SIZE_HALF_XF; not read)
        f32 maxDistance;      // 0x14 of a goal of the wandering
        f32 minDistance;      // 0x18
    };
    ASSERT_SIZE(Params, 0x1C);

    // the melody of the model (SoundMgr::SPlayCharacterMelody) when its first length characters are code
    struct MelodyEntry
    {
        const char* code;   // 0x0
        u32 length;         // 0x4
        const char* melody; // 0x8
    };
    struct MelodyTable
    {
        const MelodyEntry* entries; // 0x0
        u32 num;                    // 0x4
        const char* defaultMelody;  // 0x8 (NULL: the model)
    };

    // a value that the constructor clears (its constructor is an inline function of the original; its copy lies in
    // the shared code)
    struct Counter
    {
        DECOMP_EMIT_COPY DECOMP_NOINLINE Counter() : value(0) {} // 0x003166AC

        u32 value; // 0x0
    };

    // an angle that the constructor sets (the same)
    struct Angle
    {
        DECOMP_EMIT_COPY DECOMP_NOINLINE Angle(s16 angle) : value(angle) {} // 0x00304000

        s16 value; // 0x0
    };

    AcNpcSp(NpcTalkRecept* recept, NpcModel* model); // 0x00116D59 (Thumb)
    AcNpcSp(); // (placeholder for the derived classes that are not decompiled yet)
    virtual ~AcNpcSp(); // 0x00605F00 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00605E38 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    oml::framework::Result Calc() override; // 0x00605C30 slot 0x24
    bool StartInitialize() override; // 0x00300751 slot 0x78
    bool EndInitialize() override; // 0x00303F21 slot 0x80
    // m_IsGst
    u32 vf_0xB4() override; // 0x0075E148 slot 0xB4
    NpcModelBase* vf_0xF4() override; // 0x00605B30 slot 0xF4
    void* vf_0xF8() override; // 0x0075E15C slot 0xF8
    NpcModel* vf_0xFC() override; // 0x006059D4 slot 0xFC
    void* vf_0x100() override; // 0x0075E154 slot 0x100
    // with a return angle the talk ends when the NPC has turned back to it
    void vf_0x118() override; // 0x00605E04 slot 0x118
    // the melody of the model
    void vf_0x150() override; // 0x006053E4 slot 0x150
    // the NPC is put at the position / at the center of the unit (vf_0xB8 with the kind 0 and the angle 0; the modules
    // and AcNpcSpShop::StartInitialize call them)
    void SetPosition(const nn::math::VEC3* position); // 0x0060537C (name is ours)
    void SetPositionToUnit(s32 x, s32 z); // 0x006053A4 (name is ours)

    // the NPC waits and then wanders around its place (m_WanderGoal: the position now)
    void StartWander(); // 0x0060547C
    void UpdateWander(); // 0x0060551C
    // the recept of the NPC
    NpcSpTalkRecept* GetRecept() const; // 0x006059CC
    // the first player in the view of the NPC (player 4: all players; 4: none; no callers)
    u8 FindPlayerInView(u8 player); // 0x006059DC
    // the end check of a talk: the NPC turns back to m_ReturnAngle (true: it is there)
    bool TurnToReturnAngle(); // 0x00605A8C
    // m_IsGst is set when the current player has finished the first day (no callers)
    void Func605AF4(); // 0x00605AF4
    // the NPC turns to the own player
    void TurnToPlayer(); // 0x00605B38
    // a request to the own player with the angle from it to the NPC (Func5C1C68; meaning unknown)
    void Func605B94(); // 0x00605B94
    // BsNpcMgr::s_State.unk00 and s_Unknown95115C are set when they are free (false: they are not; the NPC is not used)
    bool SetNpcMgrState(u8 stage, const stage::NpcEntry* entry); // 0x00605BEC
    // the angle the NPC turns back to after a talk (an inline function of the original; its copy lies in the shared
    // code)
    DECOMP_EMIT_COPY void SetReturnAngle(const Angle* angle) // 0x00304008
    {
        m_ReturnAngle = *angle;
        m_HasReturnAngle = true;
    }

    static Params s_Params;
    static stage::NpcInfo s_GstInfo;
    static MelodyEntry s_MelodyEntries[10];
    static MelodyTable s_MelodyTable;

    NpcModel* m_pSpModel;                        // 0xB0C
    nnmfolw::Follower m_Follower;                // 0xB10
    Counter m_WaitTimer;                         // 0x1D70 the frames until the next goal of the wandering
    Counter m_HeadTimer;                         // 0x1D74 the frames until the head swings again
    Counter m_StuckFrames;                       // 0x1D78 the frames the NPC is stuck at a wall
    nn::math::VEC3 m_WanderGoal;               // 0x1D7C the goal of the wandering
    u32 m_FailCount;                             // 0x1D88 the goals that could not be reached
    sead::DelegateR<AcNpcSp, bool> m_ReturnDelegate; // 0x1D8C &AcNpcSp::TurnToReturnAngle
    Angle m_ReturnAngle;                         // 0x1D9C
    bool m_HasReturnAngle;                       // 0x1D9E
    bool m_IsGst;                                // 0x1D9F the NPC appears with the model "gst"
    SeadParticleHandle m_GstWaitEffect;          // 0x1DA0 PARTICLE_CGP_NPC_GST_WAIT
    SeadParticleHandle m_GstTailEffect;          // 0x1DB8 PARTICLE_CGP_NPC_GST_TAIL at the bone Params::tailBone
    s32 m_TailBone;                              // 0x1DD0 (-1: none)
};
ASSERT_OFFSET(AcNpcSp, m_pSpModel, 0xB0C);
ASSERT_OFFSET(AcNpcSp, m_Follower, 0xB10);
ASSERT_OFFSET(AcNpcSp, m_WaitTimer, 0x1D70);
ASSERT_OFFSET(AcNpcSp, m_WanderGoal, 0x1D7C);
ASSERT_OFFSET(AcNpcSp, m_FailCount, 0x1D88);
ASSERT_OFFSET(AcNpcSp, m_ReturnDelegate, 0x1D8C);
ASSERT_OFFSET(AcNpcSp, m_ReturnAngle, 0x1D9C);
ASSERT_OFFSET(AcNpcSp, m_IsGst, 0x1D9F);
ASSERT_OFFSET(AcNpcSp, m_GstWaitEffect, 0x1DA0);
ASSERT_OFFSET(AcNpcSp, m_GstTailEffect, 0x1DB8);
ASSERT_OFFSET(AcNpcSp, m_TailBone, 0x1DD0);
ASSERT_SIZE(AcNpcSp, 0x1DD4);
