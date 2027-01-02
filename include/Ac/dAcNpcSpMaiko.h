#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpcSp.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Npc/dNpcSimpleModel.h"
#include "sead/seadDelegate.h"

class BsGeneralObj;

// Katie (STR_SPNpc_name; the model of ConstPack.bin of Npc/Special): she wanders in the town, follows the player after a
// talk (m_Follower) and waits at the train station, where she takes a ticket that falls out of the train
// ("Other/ticket.bcres", a BsGeneralObj), puts it away and boards the train. The states are a table of begin and update
// functions (s_States). Class name after the RTTI, all other names are ours.
// RTTI 12AcNpcSpMaiko @ 0x008CB3B4
// vtable 0x008ED154 (vptr 0x008ED15C), offset_to_top 0, 89 entries
class AcNpcSpMaiko : public ::AcNpcSp
{
public:
    // the talk of Katie: the flow NPC_Maiko, the event 7 and the branches 96 to 105
    // RTTI N12AcNpcSpMaiko10TalkReceptE @ 0x008CD90C
    // vtable 0x008FB010 (vptr 0x008FB018), offset_to_top 0, 91 entries
    // vtable 0x008FB184 (vptr 0x008FB18C), offset_to_top -124, 14 entries
    class TalkRecept : public ::NpcSpTalkRecept
    {
    public:
        explicit TalkRecept(AcNpc* npc) : NpcSpTalkRecept(npc, STR_SPNPC_NAME_KATIE), m_Unknown275(0) {}
        // (the destructor is the one of NpcTalkRecept: the vtable has 0x0023B2D4)
        // 0x001F24F4 slot 0x04 (deleting dtor)
        // 0x00773608 (thunk)
        // 0x007735F4 (deleting thunk)
        ~TalkRecept() {} // 0x0023B2D4 (a nop that falls into the destructor of NpcTalkRecept)
        // the name, then the start of the flow NPC_Maiko
        void vf_0x104(); // 0x001F21C0 slot 0x104
        // the event 7: 0 sets AcNpcSpMaiko::m_Unknown2520, 1 clears it and ends the guard of BsNpcMgr
        s32 vf_0x140(u16 param0, u16 param1); // 0x001F21EC slot 0x140
        // the branch 96 with the parameter 0..10
        s32 vf_0x144(u32* index, u32 param); // 0x001F2274 slot 0x144
        // the branch 98 (parameter 0): 0 with m_Unknown275 == 1, else 3
        s32 vf_0x14C(u32* index, u32 param); // 0x001F24CC slot 0x14C

        AcNpcSpMaiko* GetMaiko() const { return static_cast<AcNpcSpMaiko*>(m_pNpc); }

        u8 m_Unknown275; // 0x275 (1: vf_0x64 / vf_0x114, 2: she stopped following in the town; AcNpcSpMaiko::vf_0x11C)
    };

    // the states (s_States; the names say what a state does where it is clear)
    enum State
    {
        STATE_IDLE = 0,             // NpcAction state 0
        STATE_WANDER = 1,           // AcNpcSp::StartWander / UpdateWander
        STATE_FOLLOW = 2,           // she follows the player (m_Follower)
        STATE_TALK_AFTER_FOLLOW = 3,
        STATE_STOP_FOLLOW = 4,
        STATE_UNKNOWN_5 = 5,        // 30 frames, then 6
        STATE_TALK = 6,
        STATE_STATION_WALK = 7,     // (station) to stage::detail::s_NpcPosition7 - 180 in z
        STATE_STATION_WAIT = 8,     // (station) turned to the player
        STATE_STATION_UNKNOWN_9 = 9,
        STATE_UNKNOWN_10 = 10,      // to stage::detail::s_NpcPosition0 + 48 in z
        STATE_UNKNOWN_11 = 11,      // turned to the angle 0x8000
        STATE_TRAIN_TICKET = 12,    // to the train; the ticket falls near her (g_Byte0x951304)
        STATE_TRAIN_DOOR = 13,      // to the train + stage::detail::s_NpcPosition5
        STATE_TRAIN_TURN = 14,
        STATE_TRAIN_UNKNOWN_15 = 15,
        STATE_TRAIN_UNKNOWN_16 = 16, // emoticon 15, 20 frames
        STATE_TICKET_WALK = 17,     // to the ticket
        STATE_TICKET_PICK_UP = 18,  // the ticket goes to her bone (HumanAnimName PICKUP_1)
        STATE_TICKET_TURN = 19,
        STATE_UNKNOWN_20 = 20,      // 15 frames, then 21
        STATE_UNKNOWN_21 = 21,      // emoticon 16, she looks at the train
        STATE_NUM = 22,
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (AcNpcSpMaiko::*begin)();
        void (AcNpcSpMaiko::*update)();
    };

    AcNpcSpMaiko(); // 0x001F3B60
    virtual ~AcNpcSpMaiko(); // 0x001F3D58 slot 0x00
    // 0x001F3C64 slot 0x04 (deleting dtor)
    // in the club (stage kind 0x400000) the light of the model follows the position
    oml::framework::Result Calc(); // 0x001F3870 slot 0x24
    // (not while BsNpcMgr has a player in its rectangles or Func69BA70 holds)
    bool vf_0x4C(DemoActor* actor); // 0x007126D8 slot 0x4C
    // the actor id: only while she is the guard owner of BsNpcMgr; not a post, not a structure of 84..87 or none, not a
    // structure whose inside is the stage 165
    bool vf_0x64(u32 id); // 0x001F38B0 slot 0x64
    bool StartInitialize(); // 0x001098AD slot 0x78
    // the model, then the ticket
    oml::framework::Result UpdateInitialize(); // 0x00109825 slot 0x7C
    // the first state: the station (7), following again after a load (5) or wandering (1)
    bool EndInitialize(); // 0x00109791 slot 0x80
    oml::framework::Result UpdateFinalize(); // 0x001098BD slot 0x88
    // the messages 3 and 5: the talk ends (after STATE_TALK with SequenceAfterTalk)
    void vf_0x90(u8 message); // 0x001F250C slot 0x90
    s32 SetFollowGoal(const ssys::ma::Vec3* goal, u32 doorKind); // 0x001F2C28 slot 0xC8
    void vf_0x114(); // 0x001F3830 slot 0x114
    // the state after a talk
    void vf_0x11C(); // 0x001F28C8 slot 0x11C
    // (a nop that falls into AcNpc::vf_0x120)
    void vf_0x120(); // 0x00578488 slot 0x120
    // the update of the state, then the ticket
    bool vf_0x144(); // 0x001F255C slot 0x144

    // the state: its begin function (an inline function of the original; its copy lies in the shared code)
    void ChangeState(u32 state) // 0x0030427C
    {
        m_State = state;
        (this->*s_States[state].begin)();
    }

    // the begin and update functions of the states (s_States)
    void BeginStateTalk(); // 0x001F2504
    void UpdateStateTalk(); // 0x001F2508
    void BeginStateWander(); // 0x001F26AC
    void BeginStateTrainDoor(); // 0x001F26B0
    void UpdateStateWander(); // 0x001F2754
    void UpdateStateTrainDoor(); // 0x001F2758
    void BeginStateFollow(); // 0x001F27FC
    void UpdateStateFollow(); // 0x001F2850
    void BeginStateTalkAfterFollow(); // 0x001F2960
    void BeginStateStationWalk(); // 0x001F2984
    void BeginStateUnknown11(); // 0x001F2A18
    void BeginStateTicketTurn(); // 0x001F2A60
    void UpdateStateTalkAfterFollow(); // 0x001F2B18
    void UpdateStateStationWalk(); // 0x001F2B1C
    void UpdateStateUnknown11(); // 0x001F2B9C
    void UpdateStateTicketTurn(); // 0x001F2BA0
    void BeginStateTrainUnknown15(); // 0x001F2C68
    void BeginStateTicketWalk(); // 0x001F2C9C
    void BeginStateUnknown21(); // 0x001F2D5C
    void BeginStateTrainTurn(); // 0x001F2D78
    void BeginStateStationUnknown9(); // 0x001F2DC0
    void UpdateStateTrainUnknown15(); // 0x001F2E3C
    void UpdateStateTicketWalk(); // 0x001F2EC4
    void UpdateStateUnknown21(); // 0x001F2FC4
    void UpdateStateTrainTurn(); // 0x001F3030
    void UpdateStateStationUnknown9(); // 0x001F30AC
    // the talk check of STATE_TALK (m_pTalkCheck): the player is moved next to her (PlayerStartApproachDoorEx), she plays NODOOR_OUT_1
    // and then follows (true: done)
    bool SequenceAfterTalk(); // 0x001F30B0
    void BeginStateUnknown5(); // 0x001F31A4
    void BeginStateTrainTicket(); // 0x001F31B8
    void BeginStateStationWait(); // 0x001F321C
    void UpdateStateUnknown5(); // 0x001F3268
    void UpdateStateTrainTicket(); // 0x001F3298
    void UpdateStateStationWait(); // 0x001F3480
    void BeginStateTrainUnknown16(); // 0x001F3550
    void BeginStateTicketPickUp(); // 0x001F35B8
    void UpdateStateTrainUnknown16(); // 0x001F3608
    void UpdateStateTicketPickUp(); // 0x001F3638
    void BeginStateUnknown20(); // 0x001F3780
    void UpdateStateUnknown20(); // 0x001F3794
    // she walks to the structure of the demo (GetEntranceStructureActorId) (vf_0xB8 with the kind 11)
    void WalkToDemoStructure(); // 0x001F3960
    void BeginStateStopFollow(); // 0x001F39B8
    void BeginStateUnknown10(); // 0x001F3A20
    void BeginStateIdle(); // 0x001F3ABC
    void UpdateStateStopFollow(); // 0x001F3AF0
    void UpdateStateUnknown10(); // 0x001F3AF4
    void UpdateStateIdle(); // 0x001F3B5C

    // (only ModuleStation) the instance goes to STATE_UNKNOWN_10 / STATE_TRAIN_TICKET
    static void StartUnknown10(); // 0x001F3850
    static void StartTrainTicket(); // 0x001F3760

    static AcNpcSpMaiko* s_pInstance;
    static StateFuncs s_States[STATE_NUM];

    NpcSimpleModel m_Model;                   // 0x1DD4
    TalkRecept m_Recept;                      // 0x22A8
    bool m_Unknown2520;                       // 0x2520 (the station; the event 7 sets it, STATE_STOP_FOLLOW clears it)
    bool m_IsFollowing;                       // 0x2521 (kept in Func2FC0D0()->isMaikoFollowing while the stage changes)
    bool m_Unknown2522;                       // 0x2522 (set by STATE_TALK_AFTER_FOLLOW)
    u32 m_Timer2524;                          // 0x2524 (STATE_TRAIN_UNKNOWN_16)
    u32 m_Timer;                              // 0x2528 (STATE_UNKNOWN_5, STATE_UNKNOWN_20)
    u32 m_State;                              // 0x252C State
    ssys::ma::Vec3 m_TicketPosition;          // 0x2530 the falling ticket
    ssys::ma::Vec3 m_TicketBase;              // 0x253C where it falls to
    u16 m_TicketAngle;                        // 0x2548 the swing of the falling ticket
    bool m_IsTicketFalling;                   // 0x254A
    bool m_Unknown254B;                       // 0x254B (set in the states 14, 17 and 19)
    u32 m_SequenceStep;                       // 0x254C of SequenceAfterTalk
    sead::DelegateR<AcNpcSpMaiko, bool> m_SequenceDelegate; // 0x2550 &AcNpcSpMaiko::SequenceAfterTalk
    BsGeneralObj* m_pTicket;                  // 0x2560
};
ASSERT_OFFSET(AcNpcSpMaiko, m_Model, 0x1DD4);
ASSERT_OFFSET(AcNpcSpMaiko, m_Recept, 0x22A8);
ASSERT_OFFSET(AcNpcSpMaiko, m_Unknown2520, 0x2520);
ASSERT_OFFSET(AcNpcSpMaiko, m_Timer2524, 0x2524);
ASSERT_OFFSET(AcNpcSpMaiko, m_State, 0x252C);
ASSERT_OFFSET(AcNpcSpMaiko, m_TicketPosition, 0x2530);
ASSERT_OFFSET(AcNpcSpMaiko, m_TicketBase, 0x253C);
ASSERT_OFFSET(AcNpcSpMaiko, m_TicketAngle, 0x2548);
ASSERT_OFFSET(AcNpcSpMaiko, m_SequenceStep, 0x254C);
ASSERT_OFFSET(AcNpcSpMaiko, m_SequenceDelegate, 0x2550);
ASSERT_OFFSET(AcNpcSpMaiko, m_pTicket, 0x2560);
ASSERT_SIZE(AcNpcSpMaiko, 0x2564);
