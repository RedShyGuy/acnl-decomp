#pragma once

#include "decomp.h"
#include "netgame/dGameGlobals.h"
#include "netgame/netgame_Api.h"
#include "Ac/dAcNpcSp.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Npc/dNpcSimpleModel.h"
#include "sead/seadIDelegateR.h"

// Leilani (STR_SPNPC_NAME_LEILANI; the flow is NPC_Kappei_Wife: she is the wife of Kapp'n): the tour desk of the island.
// A player chooses a tour or the return to the town (netgame::g_TourStatus, IslandMgr); the other players hear of it
// through SendAssistPacket. In a random match the players ask for a talk with her in the menu (BsMenuTab), and the
// owner of the stage tells her whom she talks to next (the one state of s_States). Class names after the RTTI,
// SendAssistPacket after libgarden, all other names are ours.
// RTTI 15AcNpcSpTourDesk @ 0x008CBE9C
// vtable 0x008F0FD4 (vptr 0x008F0FDC), offset_to_top 0, 89 entries
class AcNpcSpTourDesk : public ::AcNpcSp
{
public:
    // the check of the talk that ends the tour in a random match (TalkRecept::OnEvent, the event 7 with 3): the others
    // are told, then after 120 frames the retirement of the random match (IslandMgr) is requested and waited for
    // RTTI N15AcNpcSpTourDesk11AsyncActionE @ 0x008CDA60
    // vtable 0x008FB9C8 (vptr 0x008FB9D0), offset_to_top 0, 2 entries
    class AsyncAction : public ::sead::IDelegateR<bool>
    {
    public:
        AsyncAction() : m_Timer(0), m_Result(false), m_Step(0) {}
        // true: the check is done (m_Result)
        bool invoke() override; // 0x00282F8C slot 0x00

        u16 m_Timer;   // 0x4 (120 frames)
        bool m_Result; // 0x6 the retirement was requested and is locked
        u8 m_Step;     // 0x7
    };
    ASSERT_SIZE(AsyncAction, 8);

    // the talk of Leilani: the flow NPC_Kappei_Wife, the events 7 (the choices of the desk) and 16 (the menu of the
    // tours), the branches 96 and 97
    // RTTI N15AcNpcSpTourDesk10TalkReceptE @ 0x008CDA54
    // vtable 0x008FB814 (vptr 0x008FB81C), offset_to_top 0, 91 entries
    // vtable 0x008FB988 (vptr 0x008FB990), offset_to_top -124, 14 entries
    class TalkRecept : public ::NpcSpTalkRecept
    {
    public:
        // the flow nodes (ids and parameters; names after what they do)
        static const u16 EVENT_DESK = 7;           // the parameter: EventDesk
        static const u16 EVENT_MENU = 16;          // with the parameter 26: the menu of the tours
        static const u32 EVENT_MENU_TOURS = 26;
        static const u16 BRANCH_DESK = 96;         // the parameter: BranchDesk
        static const u16 BRANCH_STATE = 97;        // the parameter: BranchState
        enum EventDesk
        {
            EVENT_DESK_CHOOSE_TOUR = 0, // the tour of the menu (m_Tour) is chosen
            EVENT_DESK_CANCEL = 1,      // the choice is cancelled
            EVENT_DESK_RETURN = 2,      // the second parameter 1: the return to the town; else the player retires
            EVENT_DESK_END_TOUR = 3,    // the talk that ends the tour in a random match (AsyncAction)
        };
        enum BranchDesk
        {
            BRANCH_DESK_RETIRED = 0,     // 0: the retirement is locked (AsyncAction::m_Result)
            BRANCH_DESK_POCKETS = 1,     // 0: an item of the pockets or the outfit may not go on the tour
            BRANCH_DESK_CHOOSER = 2,     // 0: the own player chose
            BRANCH_DESK_MESSAGE_3 = 3,   // 0: the message 3 came (m_IsMessage3)
        };
        enum BranchState
        {
            BRANCH_STATE_NETGAME = 0,    // the type of the network game (0 none, 1 friends, 2 random match)
            BRANCH_STATE_CHOICE = 1,     // TourStatus::state (with the name of the tour)
        };

        explicit TalkRecept(AcNpc* npc)
            : NpcSpTalkRecept(npc, STR_SPNPC_NAME_LEILANI), m_Tour(-1), m_MenuTimer(0), m_IsMessage3(false), m_Message3Count(0)
        {
        }
        // (the destructor is the one of NpcTalkRecept)
        // 0x00282F08 slot 0x04 (deleting dtor)
        ~TalkRecept() override;
        // a random match: the talk ends by itself after 300 frames
        void OnMessage(script::TalkLabel* message) override; // 0x00282ECC slot 0x98
        // the name and the flow NPC_Kappei_Wife
        void vf_0x104() override; // 0x00282E9C slot 0x104
        s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // 0x002825EC slot 0x11C
        s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // 0x00282BB8 slot 0x120
        // the name of the player who chose (word 0)
        void vf_0x134() override; // 0x00282E58 slot 0x134

        AsyncAction m_Async;     // 0x278
        s8 m_Tour;               // 0x280 the tour picked in the menu (TourName)
        u32 m_MenuTimer;         // 0x284 a random match: the menu is closed after 900 frames
        bool m_IsMessage3;       // 0x288 AcNpcSpTourDesk::vf_0x90 got the message 3
        u32 m_Message3Count;     // 0x28C the branch 96 with 3 after it (from 10 on: NetGameMgr::FLAG_STATION_LOST)
    };

    // the data of the sub-packet NPC_PACKET_TOUR_DESK (names are ours)
    struct AssistPacketData
    {
        // the kinds of the data
        enum Kind
        {
            KIND_CHOOSE_TOUR = 0,      // tourName
            KIND_RETURN = 1,           // flag = returnChoice
            KIND_CANCEL = 2,
            KIND_END_TOUR = 3,         // AsyncAction
            KIND_REQUEST_TALK = 4,     // netgame::TourDeskRequestTalk
            KIND_CANCEL_TALK = 5,      // netgame::TourDeskCancelTalkRequest
            KIND_TALKER = 6,           // player: the next one Leilani talks to
            KIND_NONE = 7,
        };

        AssistPacketData() : kind(KIND_NONE), tourName(-1), player(netgame::PLAYER_NO_INVALID), flag(0) {}

        u8 kind;     // 0x0 Kind
        s8 tourName; // 0x1
        u8 player;   // 0x2
        u8 flag;     // 0x3
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (AcNpcSpTourDesk::*begin)();
        void (AcNpcSpTourDesk::*update)();
    };

    // the parameters (the static initializer sets them)
    struct Params
    {
        f32 maxDistanceX; // 0x0 the player talks to her only this near in x (the unit size * 0.8)
        f32 maxDistanceZ; // 0x4 and in front of her in z (the unit size * 2.5)
    };

    enum State
    {
        STATE_DESK = 0,
        STATE_NUM = 1,
    };

    AcNpcSpTourDesk(); // 0x00283444
    virtual ~AcNpcSpTourDesk(); // 0x002835EC slot 0x00
    // 0x002834F8 slot 0x04 (deleting dtor)
    oml::framework::Result Draw() override; // 0x0057ADC8 slot 0x30
    // only near and in front of her (s_Params), turned to her; in a random match only the talker
    bool vf_0x4C(DemoActor* actor) override; // 0x0071B5EC slot 0x4C
    bool StartInitialize() override; // 0x0010B195 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x0010B149 slot 0x7C
    bool EndInitialize() override; // 0x0010B0D9 slot 0x80
    oml::framework::Result UpdateFinalize() override; // 0x0010B1AD slot 0x88
    // the message 3: the talk keeps the camera (TalkRecept::m_IsMessage3)
    void vf_0x90(u8 message) override; // 0x00282F1C slot 0x90
    // the state after a talk
    void vf_0x11C() override; // 0x00283144 slot 0x11C
    void vf_0x12C() override; // 0x00283300 slot 0x12C
    // the update of the state
    bool vf_0x144() override; // 0x00282F44 slot 0x144
    bool vf_0x148() override; // 0x002832B8 slot 0x148

    // the begin and update function of STATE_DESK (s_States): in a random match she talks to the talker; the owner of
    // the stage picks the next one from the requests
    void BeginStateDesk(); // 0x00283358
    void UpdateStateDesk(); // 0x0028335C

    // the data goes to target as the sub-packet NPC_PACKET_TOUR_DESK of PACKET_UNKNOWN_65
    static void SendAssistPacket(netgame::PlayerNo target, const AssistPacketData& data); // 0x007D1F24 | libgarden [tier A]

    static AcNpcSpTourDesk* s_pInstance;
    static Params s_Params;
    static StateFuncs s_States[STATE_NUM];

    NpcSimpleModel m_Model;  // 0x1DD4
    TalkRecept m_Recept;     // 0x22A8
    u32 m_State;             // 0x2538 State
};
ASSERT_OFFSET(AcNpcSpTourDesk, m_Model, 0x1DD4);
ASSERT_OFFSET(AcNpcSpTourDesk, m_Recept, 0x22A8);
ASSERT_OFFSET(AcNpcSpTourDesk::TalkRecept, m_Async, 0x278);
ASSERT_OFFSET(AcNpcSpTourDesk::TalkRecept, m_Tour, 0x280);
ASSERT_OFFSET(AcNpcSpTourDesk::TalkRecept, m_MenuTimer, 0x284);
ASSERT_OFFSET(AcNpcSpTourDesk::TalkRecept, m_IsMessage3, 0x288);
ASSERT_OFFSET(AcNpcSpTourDesk::TalkRecept, m_Message3Count, 0x28C);
ASSERT_OFFSET(AcNpcSpTourDesk, m_State, 0x2538);
ASSERT_SIZE(AcNpcSpTourDesk, 0x253C);
