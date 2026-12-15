#pragma once

#include "decomp.h"
#include "Audio/dAudioObjNpc.h"
#include "collision/dCylinder.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "Npc/dNpcAction.h"
#include "Npc/dNpcHeadCtrl.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Other/dBitFlag40.h"
#include "Other/dEmoticonAction.h"
#include "Other/dFootMark.h"
#include "Other/dObjcBody.h"
#include "Other/dSeadParticleHandle.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "sead/seadDelegateR.h"
#include "stage/stage_Api.h"
#include "Utl/dUtlBase.h"
#include "Ac/dAcNpcHandle.h"
#include "Human/dHumanModel.h"

class AcStrc;
class HumanModel;
class NpcModel;
class NpcModelBase;
class NpcTalkRecept;
class PlayerModel;

namespace nw {
namespace gfx {
namespace res {
class ResModel;
} // namespace res
} // namespace gfx
} // namespace nw

// A box around the target of the camera (offsets in x and z; y is not used): the NPCs test whether a position is out
// of the view of the players with it. The functions are copies in the shared code; the destructor is out of line
// because the modules call it (class, function and member names are ours).
class NpcViewBox
{
public:
    // the default box (from 13 units left, 20 units in front of the target to 13 units right, 7 units behind it)
    NpcViewBox(); // 0x0057AF14
    NpcViewBox(const nn::math::VEC3* min, const nn::math::VEC3* max); // 0x0057AEE0
    ~NpcViewBox(); // 0x0057AF58

    // position is outside of the box around the target of the camera (false: no camera)
    DECOMP_EMIT_COPY bool IsOutside(const nn::math::VEC3_* position) const; // 0x00753618
    DECOMP_EMIT_COPY bool IsOutside(const Actor* actor) const; // 0x00753588
    // position is outside of the boxes around the views of the players from player (4: all players)
    DECOMP_EMIT_COPY bool IsOutsideOfPlayers(u8 player, const nn::math::VEC3_* position) const; // 0x0075342C
    DECOMP_EMIT_COPY bool IsOutsideOfPlayers(u8 player, const Actor* actor) const; // 0x00753424

    nn::math::VEC3 m_Min; // 0x00
    nn::math::VEC3 m_Max; // 0x0C
};
ASSERT_SIZE(NpcViewBox, 0x18);

// The actor of a NPC: its model, actions, head, foot marks, collision and its state in a network game (class name
// after the RTTI, all other names are ours unless noted).
// RTTI 5AcNpc @ 0x008CD28C
// vtable 0x008F8844 (vptr 0x008F884C), offset_to_top 0, 89 entries
class AcNpc : public ::UtlBase<DemoActor>
{
public:
    // the frames of the steps of a movement animation (the foot marks and the sounds of the steps)
    struct AnimData
    {
        AnimData(); // 0x0022CF1C
        // (inline)
        AnimData(u16 animId, const f32* frames, u16 frameNum, bool isEnabled)
            : animId(animId), pFrames(frames), frameNum(frameNum), isEnabled(isEnabled)
        {
        }

        u16 animId;            // 0x0 HumanAnimName (COUNT: none)
        const f32* pFrames;    // 0x4 the frames of the steps (left, right, left, ...)
        u16 frameNum;          // 0x8
        bool isEnabled;        // 0xA
    };

    // the animations of the NPC: waiting and the three speeds of movement (with their steps)
    struct Anims
    {
        // the generic animations 12..15 (HumanAnimName) become the animations of the NPC
        static const u16 ANIM_WAIT = 12;
        static const u16 ANIM_SLOW = 13;
        static const u16 ANIM_MIDDLE = 14;
        static const u16 ANIM_FAST = 15;

        void Set(u16 wait, u16 slow, u16 middle, u16 fast); // 0x0057AAB8
        DECOMP_NOINLINE void SetSlow(u16 animId); // 0x0057A99C
        void SetMiddle(u16 animId); // 0x0057AB88
        void SetFast(u16 animId); // 0x0057A92C
        // the animation of the NPC for animId (the others stay)
        DECOMP_EMIT_COPY static u16 Get(const u16* ids, u16 animId); // 0x0075338C

        u16 waitId;            // 0x00 HumanAnimName (NpcAction returns to it)
        u16 moveIds[3];        // 0x02 HumanAnimName: slow, middle and fast movement (NpcAction::UpdateMoveAnim)
        AnimData steps[4];     // 0x08 (the last one: NpcAction states 25/26)
    };

    // m_Flags (bits of BitFlag40; the meanings of most bits are unknown)
    enum FlagBit
    {
        FLAG_DRAW = 0,              // the model is drawn
        FLAG_UNKNOWN_1 = 1,
        FLAG_UNKNOWN_2 = 2,
        FLAG_FIXED_HEIGHT = 3,      // the height of the NPC does not come from the field
        FLAG_UNKNOWN_4 = 4,
        FLAG_UNKNOWN_5 = 5,
        FLAG_UNKNOWN_6 = 6,
        FLAG_MATRIX_DIRTY = 7,      // the unit changed: the matrices are computed again (NpcCalcMtxRequestFunction)
        FLAG_DRAWN = 8,             // the model was drawn in the last frame
        FLAG_UNKNOWN_9 = 9,
        FLAG_UNKNOWN_10 = 10,
        FLAG_NET = 11,              // the NPC has a record of NpcNetPacketMgr (NpcHeadCtrl::LookAtPlayer)
        FLAG_TALK_PLAYER = 12,      // another player talks to the NPC
        FLAG_UNKNOWN_13 = 13,
        FLAG_UNKNOWN_14 = 14,
        FLAG_UNKNOWN_15 = 15,
        FLAG_PREVIEW_HIDDEN = 16,   // the NPC is hidden while the player previews a building (OnPreview)
        FLAG_PREVIEW = 17,
        FLAG_UNKNOWN_18 = 18,
        FLAG_UNKNOWN_19 = 19,
        FLAG_UNKNOWN_20 = 20,
        FLAG_UNKNOWN_21 = 21,
        FLAG_UNKNOWN_22 = 22,
        FLAG_UNKNOWN_23 = 23,
        FLAG_NET_WAIT = 24,         // a request of the network waits for the session time m_Unknown938
        FLAG_UNKNOWN_25 = 25,
        FLAG_UNKNOWN_26 = 26,
        FLAG_UNKNOWN_27 = 27,
        FLAG_UNKNOWN_28 = 28,
        FLAG_PITFALL = 29,          // the pitfall sequence runs (Func57A784)
        FLAG_UNKNOWN_30 = 30,
        FLAG_EMOTICON = 31,         // the emoticon sequence runs (Func57ABC8)
        FLAG_UNKNOWN_32 = 32,
        FLAG_UNKNOWN_33 = 33,       // the result of Func7533C4 in the last Calc
        FLAG_UNKNOWN_34 = 34,
        FLAG_UNKNOWN_35 = 35,
        FLAG_UNIT = 36,             // the NPC is in the units of BsNpcMgr (AddUnit)
        FLAG_UNKNOWN_37 = 37,
        FLAG_UNKNOWN_38 = 38,
        FLAG_UNKNOWN_39 = 39,
    };

    class WanderSearchCandCB;

    // the handles that point at the NPC: the destructor detaches them (after the members behind it)
    struct HandleList
    {
        explicit HandleList(AcNpc* npc) : m_pFirst(NULL), m_pNpc(npc) {}
        ~HandleList()
        {
            for (AcNpcHandle* handle = m_pFirst; handle != NULL;) {
                AcNpcHandle* next = handle->m_pNext;
                handle->m_pNpc = NULL;
                handle->m_pNext = NULL;
                handle = next;
            }
        }

        AcNpcHandle* m_pFirst; // 0x0
        AcNpc* m_pNpc;         // 0x4 the NPC (AddHandle gives it to the handles)
    };

    AcNpc(NpcTalkRecept* recept, HumanModel* model); // 0x0057BF80
    AcNpc(); // (placeholder for the derived classes that are not decompiled yet)
    virtual ~AcNpc(); // 0x0057C3E0 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x0057C348 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    void HandleInitializationResult(oml::framework::Result result) override; // 0x0010C669 slot 0x10
    oml::framework::Result Calc() override; // 0x0057AF5C slot 0x24
    oml::framework::Result Draw() override; // 0x0057ADCC slot 0x30
    bool vf_0x48(DemoActor* actor) override; // 0x007536AC slot 0x48
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x0057BBBC slot 0x50
    const nn::math::VEC3_* vf_0x58() override; // 0x00752DB8 slot 0x58
    void* vf_0x5C() override; // 0x00752DAC slot 0x5C
    const nn::math::VEC3_* vf_0x60() override; // 0x00753238 slot 0x60
    bool vf_0x68(u32 value) override; // 0x00578A78 slot 0x68
    bool vf_0x6C() override; // 0x00578C24 slot 0x6C
    bool vf_0x70(DemoActor* actor) override; // 0x00752DD8 slot 0x70
    bool StartInitialize() override; // 0x00306990 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x00304175 slot 0x7C
    bool EndInitialize() override; // 0x003064C4 slot 0x80
    bool StartFinalize() override; // 0x0010C6E1 slot 0x84
    oml::framework::Result UpdateFinalize() override; // 0x003041A9 slot 0x88
    bool EndFinalize() override; // 0x0010C6AD slot 0x8C
    virtual void vf_0x90(u8 message); // 0x00578480 slot 0x90
    virtual void vf_0x94(); // 0x00578A1C slot 0x94
    virtual bool vf_0x98(); // 0x0075327C slot 0x98
    virtual s32 vf_0x9C(); // 0x00579B54 slot 0x9C
    virtual void vf_0xA0(); // 0x0057A514 slot 0xA0
    virtual void vf_0xA4(); // 0x00579EB8 slot 0xA4
    // (false: the NPC gets no index of DemoActor)
    virtual bool vf_0xA8(u16* index); // 0x00752F54 slot 0xA8
    // where the NPC holds an item (isFish: a fish or sea creature), from its hand or in front of it (BsHandItem)
    virtual bool GetHandOffset(nn::math::VEC3* out, bool isFish); // 0x007531EC slot 0xAC
    virtual s32 vf_0xB0(); // 0x007536A4 slot 0xB0
    virtual u32 vf_0xB4(); // 0x007531B8 slot 0xB4
    // the NPC is put at position with the angle (kind 5/8: without a reset of the action; meanings unknown)
    virtual bool vf_0xB8(u8 kind, const nn::math::VEC3* position, math::Angle16 angle); // 0x0057BA04 slot 0xB8
    virtual bool OnBuild(s32 x0, s32 z0, s32 x1, s32 z1, u8 flag); // 0x00578534 slot 0xBC
    virtual bool OnPreview(s32 x0, s32 z0, s32 x1, s32 z1, u8 flag); // 0x00578DAC slot 0xC0
    virtual bool OnPreviewEnd(); // 0x005795EC slot 0xC4
    // (BsNpcMgr::PassToGuardOwner, AcPlayer::BeginDoorEnter) the player enters the door at goal: a follower follows
    // there (1: it does; name is ours)
    virtual s32 SetFollowGoal(const nn::math::VEC3* goal, u32 doorKind); // 0x00579338 slot 0xC8
    virtual void OnFallToPitfall(); // 0x00579D0C slot 0xCC
    virtual void OnStrugglePitfall(); // 0x0057A03C slot 0xD0
    virtual void OnMoveOutPitfall(); // 0x00579EC8 slot 0xD4
    virtual void OnPlayerStartEmoticon(u8 emoticon); // 0x0057A680 slot 0xD8
    virtual void OnPlayerEndEmoticon(u8 emoticon); // 0x0057A64C slot 0xDC
    virtual void vf_0xE0(); // 0x00578B90 slot 0xE0
    virtual void vf_0xE4(); // 0x00578DE0 slot 0xE4
    virtual s32 vf_0xE8(const void* arg); // 0x0057BF74 slot 0xE8
    virtual bool vf_0xEC(const void* arg); // 0x00578D40 slot 0xEC
    virtual bool vf_0xF0(); // 0x0057A064 slot 0xF0
    virtual NpcModelBase* vf_0xF4(); // 0x00579EB0 slot 0xF4
    // (models of the derived classes; the types are unknown)
    virtual void* vf_0xF8(); // 0x0075328C slot 0xF8
    virtual NpcModel* vf_0xFC(); // 0x00579C58 slot 0xFC
    virtual void* vf_0x100(); // 0x00753274 slot 0x100
    virtual PlayerModel* vf_0x104(); // 0x00579D04 slot 0x104
    virtual void* vf_0x108(); // 0x00753284 slot 0x108
    virtual void* vf_0x10C(); // 0x0057A5F4 slot 0x10C
    virtual void* vf_0x110(); // 0x00753294 slot 0x110
    virtual void vf_0x114(); // 0x00579CA4 slot 0x114
    virtual void vf_0x118(); // 0x0057BF7C slot 0x118
    virtual void vf_0x11C(); // 0x00578EDC slot 0x11C
    virtual void vf_0x120(); // 0x0057848C slot 0x120
    virtual void vf_0x124(); // 0x00578C40 slot 0x124
    virtual void vf_0x128(); // 0x00579430 slot 0x128
    virtual void vf_0x12C(); // 0x00579CA0 slot 0x12C
    virtual void vf_0x130(); // 0x00579CA8 slot 0x130
    virtual bool vf_0x134(); // 0x0057A4BC slot 0x134
    virtual void vf_0x138(AcStrc* structure); // 0x00579334 slot 0x138
    virtual void vf_0x13C(AcStrc* structure, u8 message); // 0x00578484 slot 0x13C
    virtual void vf_0x140(); // 0x00578DA8 slot 0x140
    virtual bool vf_0x144(); // 0x0057850C slot 0x144
    virtual bool vf_0x148(); // 0x00579754 slot 0x148
    virtual bool vf_0x14C(); // 0x00579CE4 slot 0x14C
    virtual void vf_0x150(); // 0x00579340 slot 0x150
    virtual void vf_0x154(); // 0x00579C28 slot 0x154
    virtual void vf_0x158(); // 0x0057A5FC slot 0x158
    virtual void vf_0x15C(); // 0x00578C38 slot 0x15C
    virtual void vf_0x160(); // 0x00578C3C slot 0x160

    // the handles that point at the NPC (m_Handles)
    void AddHandle(AcNpcHandle* handle); // 0x00578514
    void RemoveHandle(AcNpcHandle* handle); // 0x00578B00
    // the NPC is turned to target within *threshold (*angle: the angle to target)
    bool IsFacing(s16* angle, const nn::math::VEC3* target, const s16* threshold); // 0x00578AA8
    // the NPC gets the default talks of demo (with the own player if the game controls the NPC or vf_0x70 agrees)
    bool OrderTalk(); // 0x00578B3C
    bool OrderTalk1(); // 0x00579588
    bool OrderTalk3(); // 0x00579504
    bool OrderTalk4(); // 0x00579700
    // the values of the user data of the model ("hitem", "fhitm", "heady", "looky", "colh", "shr", "umbs", "footp",
    // "foots", "move")
    void LoadUserData(nw::gfx::res::ResModel res); // 0x00578F64
    // the NPC takes the position and the angle of its record (false: no record or another stage)
    bool ApplyNetRecord(); // 0x00579344
    // m_TalkPlayer from the record (true: another player talks to the NPC)
    bool UpdateTalkPlayer(); // 0x00579470
    // the NPC goes into / out of the units of BsNpcMgr
    void AddUnit(); // 0x005794C8
    void RemoveUnit(); // 0x005796B0
    // the angle from the NPC to player (its own angle without player)
    math::Angle16 GetAngleToPlayer(u32 player); // 0x00579B0C
    // the effects of the network talk above the NPC and the player who talks to it
    void UpdateTalkEffects(); // 0x00579854

    // (functions of the modules and the derived classes; meanings unknown)
    void Func578A20(); // 0x00578A20
    void Func579558(DemoActor* actor); // 0x00579558
    void Func5795DC(); // 0x005795DC
    void Func579620(); // 0x00579620
    bool Func57965C(); // 0x0057965C
    void Func579C2C(); // 0x00579C2C
    void Func579CAC(); // 0x00579CAC
    // the record index of NpcNetPacketMgr with its record (NULL: none)
    void SetNetIndex(u8 index); // 0x00306D68
    // a request of the state 27 of NpcAction with priority 0
    void RequestState27(); // 0x003042BC
    // the flag 25 is set and the flag 27 becomes on (meanings unknown; AcNpcSpMaiko::EndInitialize)
    void Func3040C0(bool on); // 0x003040C0
    void Func579DE4(u8 a, u8 b); // 0x00579DE4
    void Func579EF0(); // 0x00579EF0
    bool Func579F28(); // 0x00579F28
    void Func579F50(); // 0x00579F50
    void Func579FFC(); // 0x00579FFC
    void Func57A524(); // 0x0057A524
    bool Func57A600(const void* arg); // 0x0057A600
    bool Func57A8FC(); // 0x0057A8FC
    bool Func57BABC(); // 0x0057BABC
    // the delegates of the sequences (sead::DelegateR<AcNpc, bool>; true: the sequence ends)
    bool Func579770(); // 0x00579770
    bool Func57A0C0(); // 0x0057A0C0
    bool Func57A784(); // 0x0057A784
    bool Func57ABC8(); // 0x0057ABC8
    bool Func75329C(); // 0x0075329C
    bool Func7532E4(); // 0x007532E4
    bool Func753344(); // 0x00753344

    // (inline functions of the header; their copies lie in the shared code)
    DECOMP_EMIT_COPY bool Func752DE0(DemoActor* actor, bool flag); // 0x00752DE0
    // the distance in x and z from position (NULL: the NPC) to player (no player: 160 units)
    DECOMP_EMIT_COPY f32 GetDistanceToPlayer(u8 player, const nn::math::VEC3_* position, bool flag); // 0x00752F5C
    // the nearest player (findNearest; else the first one) within maxDistance from position (NULL: the NPC), not
    // exclude; checkFacing: in the view of the NPC, checkHeight: within 1.5 units of height (4: none)
    DECOMP_EMIT_COPY u8 FindNearestPlayer(u8 player, bool checkFacing, bool checkHeight, f32 maxDistance, u8 exclude,
                                          bool findNearest, const nn::math::VEC3_* position); // 0x00752FF4
    DECOMP_EMIT_COPY math::Angle16 GetAngleTo(const Actor* actor); // 0x007531C0
    DECOMP_EMIT_COPY void GetUnit(s32* x, s32* z) const; // 0x00753224
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool Func7533C4(); // 0x007533C4
    DECOMP_EMIT_COPY bool Func7536D8(); // 0x007536D8

    // the bits of the flags (inline; the calls of BitFlag40 are out of line)
    bool IsFlag(u32 bit) const { return (m_Flags.m_Bits[bit >> 3] >> (bit & 7)) & 1; }
    void OnFlag(u32 bit) { m_Flags.m_Bits[bit >> 3] |= 1 << (bit & 7); }
    void OffFlag(u32 bit) { m_Flags.m_Bits[bit >> 3] &= ~(1 << (bit & 7)); }

    HumanModel* m_pModel;                  // 0x068 (the model of the NPC; SeaDemoCtrl plays its animations)
    HumanModel::RootCtrl* m_pRootCtrl;     // 0x06C of the NpcModelBase (vf_0xF4); its translation moves the cylinder
    HandleList m_Handles;                  // 0x070
    NpcAction m_Action;                    // 0x078
    NpcHeadCtrl m_HeadCtrl;                // 0x5D0
    NpcTalkRecept* m_pRecept;              // 0x660 (of the derived class)
    FootMark m_FootMark;                   // 0x664
    u8 m_FootMarkKind;                     // 0x7F4 FootMark::Kind (user data "footp", default 3)
    f32 m_FootMarkScaleX;                  // 0x7F8 (user data "foots")
    f32 m_FootMarkScaleZ;                  // 0x7FC
    nn::math::VEC3 m_TopPosition;          // 0x800 (vf_0x5C; a position of the model with m_TopOffsetY)
    nn::math::VEC3 m_Unknown80C;           // 0x80C (vf_0x60)
    u8 _818[0x824 - 0x818];
    f32 m_TopOffsetY;                      // 0x824 (user data "heady")
    f32 m_HeadOffsetY;                     // 0x828 (user data "looky"; NpcHeadCtrl: HumanModel::HeadCtrl::m_TargetOffsetY)
    s32 m_MoveFrames;                      // 0x82C the frames of the movement (-1 at most)
    Anims m_Anims;                         // 0x830
    NpcViewBox m_ViewBox;                  // 0x868
    collision::Cylinder m_Cylinder;        // 0x880
    bgcheck::MoveTest m_MoveTest;          // 0x89C
    ObjcBody m_Body;                       // 0x8E8
    u32 m_BodyUnknown;                     // 0x928 (ObjcBody::m_Unknown3C while the NPC is controlled locally)
    u32 m_BodyUnknownBackup;               // 0x92C
    f32 m_BodyRadius;                      // 0x930 (the radius of m_Cylinder)
    f32 m_BodyHeight;                      // 0x934 (user data "colh")
    u32 m_Unknown938;                      // 0x938 (a session time of the network; BsNpcMgr::SetValueOfKind)
    nn::math::VEC3 m_Velocity;             // 0x93C (NpcMove; y: the fall speed)
    u16 m_Unknown948;                      // 0x948
    bool m_IsMoving;                       // 0x94A
    u8 m_TalkPlayer;                       // 0x94B netgame::PlayerNo (4: none)
    s8 m_BodyGrowFrames;                   // 0x94C (10: the cylinder grows back to m_BodyRadius)
    nn::math::VEC3 m_Move;                 // 0x950 the movement of the frame
    math::Angle16 m_MoveAngle;             // 0x95C
    u8 m_NetIndex;                         // 0x95E the index of the record of NpcNetPacketMgr (INDEX_NONE: none)
    sead::IDelegateR<bool>* m_pTalkCheck;  // 0x960 (vf_0x14C)
    sead::IDelegateR<bool>* m_pSequence;   // 0x964 a sequence of the NPC (Calc calls it until it returns true)
    sead::IDelegateR<bool>* m_pStepCheck;  // 0x968 (Calc calls it on a step)
    sead::DelegateR<AcNpc, bool> m_TalkDelegate;     // 0x96C &AcNpc::Func57A0C0
    sead::IDelegateR<bool>* m_pTalkCheckOverride;    // 0x97C (vf_0x50; NULL: m_TalkDelegate)
    sead::DelegateR<AcNpc, bool> m_SequenceDelegate; // 0x980 (pitfall, emoticons)
    sead::DelegateR<AcNpc, bool> m_Delegate990;      // 0x990 &AcNpc::Func579770
    bool (AcNpc::*m_pIsTalkable)();        // 0x9A0 (set by the derived classes)
    stage::NpcInfo m_Info;                 // 0x9A8 how the NPC is identified (BsNpcMgr::FindNpc)
    s32 m_Unknown9B0;                      // 0x9B0 (-1)
    AudioObjNpc m_Audio;                   // 0x9B4
    NpcNetPacketMgr::Record* m_pNetRecord; // 0xAA0
    SeadParticleHandle m_TalkEffect;       // 0xAA4 PARTICLE_CGU_MP_TALK at the bone "feel" of the NPC
    SeadParticleHandle m_PlayerTalkEffect; // 0xABC PARTICLE_CGU_MP_TALK at the bone "feel" of the talking player
    const f32* m_pHandItemOffset;          // 0xAD4 (user data "hitem": y and z of an item)
    const f32* m_pHandFishOffset;          // 0xAD8 (user data "fhitm": x, y and z of a fish)
    f32 m_ShadowRadiusX;                   // 0xADC (user data "shr", 16)
    f32 m_ShadowRadiusZ;                   // 0xAE0 (16)
    f32 m_UnknownAE4;                      // 0xAE4 (1)
    f32 m_ToolScale;                       // 0xAE8 (user data "umbs", 1; NpcAction state 18 shows an opened umbrella with it)
    s32 m_UnitX;                           // 0xAEC the unit of the NPC (-1: none yet)
    s32 m_UnitZ;                           // 0xAF0
    u16 m_DemoIndex;                       // 0xAF4 the index of DemoActor (vf_0xA8)
    u16 m_TalkState;                       // 0xAF6 (Func57A0C0)
    u16 m_UnknownAF8;                      // 0xAF8
    u16 m_SequenceState;                   // 0xAFA (Func57A784, Func57ABC8)
    u16 m_SequenceTimer;                   // 0xAFC
    u16 m_UnknownAFE;                      // 0xAFE (frames; Func579770)
    u16 m_EmoticonKind;                    // 0xB00 (the low byte: 1 selects the second table of 0x2F95C0)
    u16 m_Emoticon;                        // 0xB02 the emoticon of the player that the NPC answers
    u16 m_EmoticonCount;                   // 0xB04 (3)
    BitFlag40 m_Flags;                     // 0xB06 FlagBit
    u8 _B0B;
};
ASSERT_OFFSET(AcNpc, m_Action, 0x78);
ASSERT_OFFSET(AcNpc, m_HeadCtrl, 0x5D0);
ASSERT_OFFSET(AcNpc, m_FootMark, 0x664);
ASSERT_OFFSET(AcNpc, m_TopPosition, 0x800);
ASSERT_OFFSET(AcNpc, m_HeadOffsetY, 0x828);
ASSERT_OFFSET(AcNpc, m_Anims, 0x830);
ASSERT_OFFSET(AcNpc, m_ViewBox, 0x868);
ASSERT_OFFSET(AcNpc, m_Body, 0x8E8);
ASSERT_OFFSET(AcNpc, m_Velocity, 0x93C);
ASSERT_OFFSET(AcNpc, m_NetIndex, 0x95E);
ASSERT_OFFSET(AcNpc, m_TalkDelegate, 0x96C);
ASSERT_OFFSET(AcNpc, m_Delegate990, 0x990);
ASSERT_OFFSET(AcNpc, m_Info, 0x9A8);
ASSERT_OFFSET(AcNpc, m_Audio, 0x9B4);
ASSERT_SIZE(AcNpc, 0xB0C);
ASSERT_OFFSET(AcNpc, m_pNetRecord, 0xAA0);
ASSERT_OFFSET(AcNpc, m_ToolScale, 0xAE8);
ASSERT_OFFSET(AcNpc, m_Flags, 0xB06);
