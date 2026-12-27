#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Npc/dNpcSimpleModel.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Road/dRoadSearchCand.h"
#include "script/dStrSpNpcNameLabel.h"

// Shrunk before he opens Club LOL (STR_SPNPC_NAME_SHRUNK): in the town he waits until the demo takes him (STATE_WAIT_DEMO),
// after the talk he walks around on short paths of a road search (STATE_WANDER); elsewhere (Main Street) he stands
// (STATE_STAND). His talk hands out the Signature Sheet of the petition for Club LOL and takes it back (SvClubLol in the
// shops of the town). The states are a table of begin and update functions (s_States). Class names after the
// RTTI, all other names are ours.
// RTTI 15AcNpcSpPreSisyo @ 0x008CBE84
// vtable 0x008F0CFC (vptr 0x008F0D04), offset_to_top 0, 89 entries
class AcNpcSpPreSisyo : public ::AcNpcSp
{
public:
    // the talk of Shrunk: the flows NPC_Shisho_Visit (in the town) and NPC_Shisho_Downtown, the branches 96 and 97 and
    // the hand-over of the Signature Sheet
    // RTTI N15AcNpcSpPreSisyo10TalkReceptE @ 0x008CDA3C
    // vtable 0x008FB4AC (vptr 0x008FB4B4), offset_to_top 0, 91 entries
    // vtable 0x008FB620 (vptr 0x008FB628), offset_to_top -124, 14 entries
    class TalkRecept : public ::NpcSpTalkRecept
    {
    public:
        explicit TalkRecept(AcNpc* npc) : NpcSpTalkRecept(npc, STR_SPNPC_NAME_SHRUNK) { m_Unknown275 = false; }
        // 0x0027EED8 (deleting dtor)
        // 0x00773838 (thunk)
        // 0x00773824 (deleting thunk)
        ~TalkRecept() {} // 0x0027EEE8 (a b into the destructor of NpcTalkRecept)
        // the name, then the start of the flow of the stage
        void vf_0x104(); // 0x0027EC88 slot 0x104
        // the events that hand the Signature Sheet over (Event::KIND_NPC_PASS/KIND_PLAYER_PASS/KIND_PLAYER_PUT_AWAY/
        // KIND_NPC_PUT_AWAY)
        void vf_0x108(const Event* event); // 0x0027EDF4 slot 0x108
        // the event 7: nothing
        s32 vf_0x140(u16 param0, u16 param1); // 0x0027ECF8 slot 0x140
        // the branch 96 (parameter 0): 0 when the player has a Signature Sheet in the pockets, else 1
        s32 vf_0x144(u32* index, u32 param); // 0x0027ED00 slot 0x144
        // the branch 97 (parameter 0): the signatures of the petition: 0 none, 1 some, 2 all
        s32 vf_0x148(u32* index, u32 param); // 0x0027ED94 slot 0x148

        bool m_Unknown275; // 0x275 (cleared after a talk)
    };

    // the states (s_States; the names say what a state does)
    enum State
    {
        STATE_WAIT_DEMO = 0, // he waits until demo::SetPendingActor takes him (in the town)
        STATE_WANDER = 1,    // he walks the paths of m_Search (after the talk in the town)
        STATE_STAND = 2,     // he stands (on the other stages)
        STATE_NUM = 3,
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (AcNpcSpPreSisyo::*begin)();
        void (AcNpcSpPreSisyo::*update)();
    };

    // the half size of the window of the road search around him (in units)
    static const s32 SEARCH_ROOT_OFFSET = 7;
    // the frames of a wait between two paths, and the frames he may be stuck or move before he waits
    static const u32 WANDER_WAIT_FRAMES = 60;
    static const u32 WANDER_STUCK_FRAMES = 60;
    static const u32 WANDER_MOVE_FRAMES = 60;
    // a path goes on with the chance WANDER_GO_ON of WANDER_GO_ON_RANGE
    static const s32 WANDER_GO_ON = 4;
    static const u32 WANDER_GO_ON_RANGE = 5;

    AcNpcSpPreSisyo(); // 0x0027F548
    virtual ~AcNpcSpPreSisyo(); // 0x0027F7D4 slot 0x00
    // 0x0027F6E0 slot 0x04 (deleting dtor)
    // (only the slot of DemoActor; a nop that falls into it)
    bool vf_0x4C(DemoActor* actor); // 0x00770574 slot 0x4C
    bool StartInitialize(); // 0x0010B011 slot 0x78
    oml::framework::Result UpdateInitialize(); // 0x0010AFE5 slot 0x7C
    // the state by the stage
    bool EndInitialize(); // 0x0010AF91 slot 0x80
    oml::framework::Result UpdateFinalize(); // 0x0010B021 slot 0x88
    // after a talk: from STATE_WAIT_DEMO to STATE_WANDER
    void vf_0x11C(); // 0x0027F184 slot 0x11C
    void vf_0x120(); // 0x0027EEEC slot 0x120
    // the update of the state
    bool vf_0x144(); // 0x0027EEF0 slot 0x144

    // the state: its begin function (an inline function of the original; the Thumb code calls its copy in the shared
    // code)
    void ChangeState(u32 state) // 0x00305DF0
    {
        m_State = state;
        (this->*s_States[state].begin)();
    }

    // the window of m_Search around him (clamped to the field, else at the block of Func307340) with its blocked
    // units (AStarForeachPreSisyoCB)
    void SetupSearchRoot(); // 0x0027F1F0
    // a path from him to a random candidate of m_Search
    void StartSearch(); // 0x0027F468

    // the begin and update functions of the states (s_States)
    void BeginStateWaitDemo(); // 0x0027F138
    void UpdateStateWaitDemo(); // 0x0027F14C
    void BeginStateWander(); // 0x0027EF38
    void UpdateStateWander(); // 0x0027EF60
    void BeginStateStand(); // 0x0027F538
    void UpdateStateStand(); // 0x0027F544

    static StateFuncs s_States[STATE_NUM];

    NpcSimpleModel m_Model;                                  // 0x1DD4
    TalkRecept m_Recept;                                     // 0x22A8
    RoadSearchCand<16, 16, IRootLocateRelative> m_Search;    // 0x2520
    u32 m_State;                                             // 0x3994 State
    u32 m_DemoCount;                                         // 0x3998 (STATE_WAIT_DEMO: 1 when the demo took him)
};
ASSERT_OFFSET(AcNpcSpPreSisyo, m_Model, 0x1DD4);
ASSERT_OFFSET(AcNpcSpPreSisyo, m_Recept, 0x22A8);
ASSERT_OFFSET(AcNpcSpPreSisyo::TalkRecept, m_Unknown275, 0x275);
ASSERT_SIZE(AcNpcSpPreSisyo::TalkRecept, 0x278);
ASSERT_OFFSET(AcNpcSpPreSisyo, m_Search, 0x2520);
ASSERT_OFFSET(AcNpcSpPreSisyo, m_State, 0x3994);
ASSERT_OFFSET(AcNpcSpPreSisyo, m_DemoCount, 0x3998);
ASSERT_SIZE(AcNpcSpPreSisyo, 0x399C);
