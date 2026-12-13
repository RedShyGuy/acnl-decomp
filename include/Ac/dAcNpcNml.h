#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Ac/dAcNpc.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcModel.h"
#include "Other/dSeadParticleHandle.h"
#include "Sv/dSvFgName.h"

class NpcModelBase;
struct SvNpc;
struct NpcNmlRecord;

// The base of the villagers (the derived classes AcNpcIn, AcNpcOut, AcNpcDt, AcNpcApril lie in the modules): the model
// with tops, tool and accessory (m_Model), the feeling that the villager shows with an animation, a particle and a
// sound (m_Feeling), the save data of the villager (m_pSvNpc, from its index in the town m_VillagerIndex) and its record
// of the villager manager (m_pRecord, NpcNmlRecord). Class name after the RTTI, all other names are ours.
// RTTI 8AcNpcNml @ 0x008CD428
// vtable 0x008F952C (vptr 0x008F9534), offset_to_top 0, 105 entries
class AcNpcNml : public ::AcNpc
{
public:
    class TalkRcpt;

    // the feeling of the villager on the field (the record keeps the lasting one): an animation of waiting and walking
    // (s_WaitAnims/s_SlowAnims) and for some kinds a particle and a sound (s_StateFuncs). The state is the kind whose
    // animation runs (NpcFeeling::KIND_NUM: none).
    class FeelingCtrl : public ::NpcFeeling
    {
    public:
        typedef void (FeelingCtrl::*StateFunc)(AcNpcNml* npc);

        DECOMP_NOINLINE FeelingCtrl(); // 0x0063351C
        // (a copy that lies in the code of the villager manager)
        DECOMP_NOINLINE ~FeelingCtrl(); // 0x0051E6C4

        // the feeling kind starts for minutes (no kind while the feeling is not shown, see CanShow; keep: s8 of
        // NpcFeeling); the next Update applies it
        void Start(u8 kind, u16 minutes, s8 keep); // 0x00632EB0
        // the frame: the feeling of the record becomes the own one, the animations and the effects follow it (true: the
        // villager shows a feeling or sleeps)
        bool Update(AcNpcNml* npc); // 0x006331A0
        // the villager sleeps (a particle PARTICLE_CG_NPC_SLEEP at the bone BONE_FEEL instead of the feeling)
        void EndSleep(); // 0x00632D78
        // the feeling of the record ends (the effect is killed)
        void End(AcNpcNml* npc); // 0x00633178
        // the animations of kind become the animations of the villager (kind 4 shows the one of NpcAction / 2 or 3 after
        // the slot 0x9C of AcNpc)
        void ApplyAnims(AcNpcNml* npc, u32 kind); // 0x006333DC
        // after the preview (OnPreview): the animation of the record without the effect, then kill
        DECOMP_NOINLINE void ApplyRecordAnims(AcNpcNml* npc, bool kill); // 0x00633120
        // after the start of the stage (vf_0x11C, OnPreviewEnd): the animations of the record and its state
        void ApplyRecord(AcNpcNml* npc); // 0x00632834

        // the effect of the state stops (kill: at once, else it fades)
        DECOMP_NOINLINE void StopEffect(bool kill); // 0x00632F00

        // a feeling is shown (cached for the frame in s_CanShow; not while m_IsBlocked, in the network, in the Dream
        // Suite, in a structure of the villager or when the player is busy)
        bool CanShow(); // 0x00632F60

        static const u16 s_WaitAnims[NpcFeeling::KIND_NUM];
        static const u16 s_SlowAnims[NpcFeeling::KIND_NUM];
        static const StateFunc s_StateFuncs[NpcFeeling::KIND_NUM];
        static const StateFunc s_NoState;

        // the cache of CanShow for one frame (0x0094EABC)
        struct CanShowCache
        {
            bool isValid; // 0x0
            bool value;   // 0x1
        };
        static CanShowCache s_CanShow;

    private:
        // the animation of the model is the one of kind (kind >= KIND_NUM: any feeling); slot 0 = wait, 1 = slow
        DECOMP_NOINLINE bool IsFeelingAnim(AcNpcNml* npc, u32 kind); // 0x00632798
        // the state follows kind (the animation of the model decides when the feeling changes)
        void ChangeState(AcNpcNml* npc, u32 kind); // 0x006328BC
        // the particle id at the bone BONE_FEEL of the villager (the same one goes on)
        void StartEffect(AcNpcNml* npc, u32 effectId); // 0x0063306C
        // the states of the kinds with an effect
        void StateSad(AcNpcNml* npc); // 0x00632B1C
        void StateHappy(AcNpcNml* npc); // 0x00632BB0
        void StateAngry(AcNpcNml* npc); // 0x00632CE4
        void StateAseru(AcNpcNml* npc); // 0x00632DA4
        void StateWorry(AcNpcNml* npc); // 0x00632E1C

    public:
        u8 m_State;                  // 0x10 NpcFeeling::Kind of the animation (KIND_NUM: none)
        StateFunc m_pStateFunc;      // 0x14 of m_State (NULL: none)
        SeadParticleHandle m_Effect; // 0x1C
        s32 m_EffectId;              // 0x34 ParticleId of m_Effect (-1: none)
        bool m_IsLooped;             // 0x38 (cleared; meaning unknown)
        bool m_IsStarted;            // 0x39 Start was called; the next Update applies the feeling
        bool m_IsEffectOn;           // 0x3A the states play their effect
        bool m_IsBlocked;            // 0x3B no feeling is shown (CanShow)
        bool m_IsSleeping;           // 0x3C (EndSleep)
    };

    AcNpcNml(NpcTalkRecept* recept, HumanModel* model); // 0x0064CEA8
    AcNpcNml(); // (placeholder for the derived classes that are not decompiled yet)
    virtual ~AcNpcNml(); // 0x0064CF28 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x0064CF18 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    // the model is drawn: the stage of the record is the current one (else the model is hidden by its slot 0x4C)
    oml::framework::Result Draw() override; // 0x00632744 slot 0x30
    // the talk with actor: not while m_IsTalkBlocked, and not with the own player when he holds an item of kind 20
    bool vf_0x48(DemoActor* actor) override; // 0x00762FF8 slot 0x48
    // the messages 2, 4 and 8: the talk recept clears its state and m_Item1020 becomes empty
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x0064CE5C slot 0x50
    bool StartInitialize() override; // 0x00117065 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x00116FB1 slot 0x7C
    bool EndInitialize() override; // 0x00116F4D slot 0x80
    oml::framework::Result UpdateFinalize() override; // 0x00117081 slot 0x88
    // Func2FE510 of the save data (8 without one)
    s32 vf_0xB0() override; // 0x00762FDC slot 0xB0
    bool OnPreview(s32 x0, s32 z0, s32 x1, s32 z1, u8 flag) override; // 0x006320B4 slot 0xC0
    bool OnPreviewEnd() override; // 0x0063240C slot 0xC4
    // not while the record shows a feeling
    void OnPlayerStartEmoticon(u8 emoticon) override; // 0x00632704 slot 0xD8
    NpcModelBase* vf_0xF4() override; // 0x00632594 slot 0xF4
    void* vf_0xF8() override; // 0x0076155C slot 0xF8
    NpcModel* vf_0xFC() override; // 0x006324D8 slot 0xFC
    void* vf_0x100() override; // 0x00761118 slot 0x100
    void vf_0x11C() override; // 0x006320F4 slot 0x11C
    // the talk recept of m_pPartner joins the talk
    void vf_0x120() override; // 0x00631F58 slot 0x120
    void vf_0x128() override; // 0x00632188 slot 0x128
    // the melody of the villager model
    void vf_0x150() override; // 0x00632154 slot 0x150
    // a packet with the shirt of the villager
    void vf_0x154() override; // 0x00632478 slot 0x154
    // a packet with the item 0x8E6 of the villager
    void vf_0x158() override; // 0x00632608 slot 0x158
    void vf_0x15C() override; // 0x0063203C slot 0x15C
    void vf_0x160() override; // 0x00632078 slot 0x160
    // (the empty item)
    virtual const SvFgName* vf_0x164(); // 0x00760B94 slot 0x164
    virtual void vf_0x168(); // 0x0064CE58 slot 0x168
    virtual void vf_0x16C(); // 0x00632514 slot 0x16C
    virtual bool vf_0x170(); // 0x00632404 slot 0x170
    virtual bool vf_0x174(); // 0x0063258C slot 0x174
    virtual bool vf_0x178(); // 0x00760B84 slot 0x178
    virtual bool vf_0x17C(); // 0x00760B7C slot 0x17C
    // the conditions of GetTalkResult (true: the result 0)
    virtual bool vf_0x180(); // 0x00763080 slot 0x180
    virtual bool vf_0x184(); // 0x0076164C slot 0x184
    virtual bool vf_0x188(); // 0x00760BA0 slot 0x188
    virtual bool vf_0x18C(); // 0x00760B8C slot 0x18C
    virtual bool vf_0x190(); // 0x00763088 slot 0x190
    virtual bool vf_0x194(); // 0x00760BA8 slot 0x194
    virtual void vf_0x198(); // 0x00632140 slot 0x198
    // the save data and the record of the villager from m_Info
    virtual void vf_0x19C(); // 0x00631FB4 slot 0x19C
    virtual void vf_0x1A0(); // 0x00632604 slot 0x1A0

    // (functions of the modules and the talk; meanings unknown)
    // the counter of the record (NULL: no record)
    u8* GetRecordCounter(); // 0x00631FF8
    void ClearRecordCounter(); // 0x0063200C
    void DecreaseRecordCounter(); // 0x0063242C
    bool Func632648(const SvPlayerOutfit* outfit); // 0x00632648 (static)
    bool Func6325A0(const void* arg); // 0x006325A0 (static)
    // (after a talk; the bits 5 and 6 of the flags of the talk)
    void Func6321E0(TalkRcpt* talk); // 0x006321E0
    // the counter of the record may change by delta (a delta below 0 at any feeling)
    DECOMP_EMIT_COPY bool CanChangeRecordCounter(s32 delta); // 0x00761568
    // a reason (0..17) why the villager does not ...; 18: none
    DECOMP_EMIT_COPY u8 GetTalkResult(); // 0x00761124
    // the result of GetTalkResult goes to *result (NULL: not), true unless 18
    DECOMP_EMIT_COPY bool HasTalkResult(u8* result); // 0x00761628
    // the own player carries the item 0x33BC (or a variant; all: the first 16 slots must not)
    DECOMP_EMIT_COPY bool Func760BB0(bool all); // 0x00760BB0
    // the offsets of the items (two tables)
    static const nn::math::VEC3_* Func6324E4(bool flag); // 0x006324E4
    static const nn::math::VEC3_* Func6324FC(bool flag); // 0x006324FC

    NpcModel m_Model;           // 0xB0C
    FeelingCtrl m_Feeling;      // 0xFE0
    SvFgName m_Item1020;        // 0x1020 (empty after the messages 2/4/8)
    AcNpcNml* m_pPartner;       // 0x1024 its talk recept joins the talk (vf_0x120)
    SvNpc* m_pSvNpc;            // 0x1028 the save data of the villager
    NpcNmlRecord* m_pRecord;    // 0x102C the record of the villager manager (NULL: none)
    s32 m_VillagerIndex;        // 0x1030 the index of the villager in the town (m_Info, -1: none)
    u8 m_Unknown1034;           // 0x1034 (0xFF; 0xFF after vf_0x11C without m_pRecept's flag 0x20E)
    bool m_IsTalkBlocked;       // 0x1035 (vf_0x48)
    u8 m_Unknown1036;           // 0x1036
    u8 _1037;
};
ASSERT_OFFSET(AcNpcNml, m_Model, 0xB0C);
ASSERT_OFFSET(AcNpcNml, m_Feeling, 0xFE0);
ASSERT_OFFSET(AcNpcNml, m_Item1020, 0x1020);
ASSERT_OFFSET(AcNpcNml, m_VillagerIndex, 0x1030);
ASSERT_SIZE(AcNpcNml::FeelingCtrl, 0x40);
ASSERT_OFFSET(AcNpcNml::FeelingCtrl, m_State, 0x10);
ASSERT_OFFSET(AcNpcNml::FeelingCtrl, m_pStateFunc, 0x14);
ASSERT_OFFSET(AcNpcNml::FeelingCtrl, m_Effect, 0x1C);
ASSERT_OFFSET(AcNpcNml::FeelingCtrl, m_EffectId, 0x34);
ASSERT_OFFSET(AcNpcNml::FeelingCtrl, m_IsSleeping, 0x3C);
ASSERT_SIZE(AcNpcNml, 0x1038);
