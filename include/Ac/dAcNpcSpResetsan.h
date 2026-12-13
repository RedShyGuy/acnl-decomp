#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Npc/dNpcResetModel.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "sead/seadDelegate.h"

namespace libms {
class Flow;
class FlowNodeEvent;
} // namespace libms

// an NPC of ModulePlSelect that Resetti talks with on the stage PlayerSelect (the module sets it into
// AcNpcSpResetsan::m_pPlSelectNpc; its class is not decompiled yet, names are ours)
struct ResetsanPlSelectNpc : public AcNpc
{
    u8 _unknownB0C[0x2884 - 0xB0C];
    u8 m_Unknown2884; // 0x2884 (Resetti sets 0 when he comes and 1 when he has left)
};

// Mr. Resetti (STR_SPNPC_NAME_MR_RESETTI; model "mol"). In the town he comes up in front of the house of the player who
// has not saved (the flows NPC_Reset_Greet the first time and NPC_Reset), on the stage PlayerSelect the module starts
// his talk. He blocks the menus while he is there. Class names after the RTTI, all other names are ours.
// RTTI 15AcNpcSpResetsan @ 0x008CBE90
// vtable 0x008F0E68 (vptr 0x008F0E70), offset_to_top 0, 89 entries
class AcNpcSpResetsan : public ::AcNpcSp
{
public:
    // the talk of Resetti: the flows NPC_Reset_Greet and NPC_Reset (the event 7 and the branches 96, 97 and 100) and
    // the events of ModulePlSelect
    // RTTI N15AcNpcSpResetsan10TalkReceptE @ 0x008CDA48
    // vtable 0x008FB660 (vptr 0x008FB668), offset_to_top 0, 91 entries
    // vtable 0x008FB7D4 (vptr 0x008FB7DC), offset_to_top -124, 14 entries
    class TalkRecept : public ::NpcSpTalkRecept
    {
    public:
        // the parameters of the event 7 in NPC_Reset (EventReset)
        enum EventReset
        {
            EVENT_RESET_APPEAR = 0,         // he comes up, then the talk goes on
            EVENT_RESET_EXIT = 1,           // the talk ends and he digs away
            EVENT_RESET_APPEAR_TURNED = 2,  // he comes up with his back to the player
            EVENT_RESET_TURN = 3,           // he turns to the player
            EVENT_RESET_COUNT_PRESSES = 4,  // the presses of A/B/X/Y are counted until the branch 97 (s_PressHook)
            EVENT_RESET_DIVE = 5,           // he digs down and comes up again
            EVENT_RESET_COUNT_VISIT = 6,    // SvPlayerFlags::unk_0x0_0 + 1 (at most 15; the branch 100 reads it)
            EVENT_RESET_NAME = 7,           // his name of the table of the special characters
        };
        // the parameters of the event 7 in NPC_Reset_Greet (EventGreet)
        enum EventGreet
        {
            EVENT_GREET_APPEAR = 0,
            EVENT_GREET_EXIT = 1,
            EVENT_GREET_NAME = 2,
        };
        // the first parameter of the events of ModulePlSelect (OnPlayerSelectEvent)
        enum EventPlSelect
        {
            EVENT_PL_SELECT_APPEAR = 1,     // he comes up next to the NPC of the module
            EVENT_PL_SELECT_NAME = 2,
            EVENT_PL_SELECT_EXIT = 3,       // he digs away and the camera goes back to the NPC of the module
        };
        // the parameter of the branches 96 (NPC_Reset_Greet), 97 and 100 (NPC_Reset)
        static const u32 BRANCH_PARAM = 0;
        // the event of ModulePlSelect (FlowNodeEvent::GetKind)
        static const u8 EVENT_KIND_PL_SELECT = 1;
        // the presses of the branch 97: more than this (index 1) / at least this (index 2)
        static const u32 PRESSES_FEW = 5;
        static const u32 PRESSES_MANY = 100;
        // the presses as the word 0 (at most)
        static const s32 PRESSES_MAX = 999;
        // the branch 100: SvPlayerFlags::unk_0x0_0 (at most)
        static const u32 VISIT_INDEX_MAX = 5;
        static const u32 VISIT_COUNT_MAX = 15;

        // an event or a branch by the name of the flow
        typedef s32 (TalkRecept::*EventFunc)(u16 param0, u16 param1);
        typedef s32 (TalkRecept::*BranchFunc)(u32* index, u32 param);
        template <typename T>
        struct FlowEntry
        {
            const char* name; // 0x0
            u32 length;       // 0x4 (with the null character)
            T func;           // 0x8
        };
        template <typename T>
        struct FlowTable
        {
            FlowEntry<T>* entries; // 0x0
            u32 num;               // 0x4
            T defaultFunc;         // 0x8 (NULL: none)
        };

        explicit TalkRecept(AcNpc* npc) : NpcSpTalkRecept(npc, -1) { m_Unknown275 = false; }
        // (the destructor is the one of NpcTalkRecept)
        // 0x00280F18 slot 0x04 (deleting dtor)
        ~TalkRecept() override;
        // the name and the music; the flow NPC_Reset_Greet the first time, else NPC_Reset
        void vf_0x104() override; // 0x00280118 slot 0x104
        // the event 7 and the branch 96 by the flow (s_EventTable / s_BranchTable)
        s32 vf_0x140(u16 param0, u16 param1) override; // 0x002801D4 slot 0x140
        s32 vf_0x144(u32* index, u32 param) override; // 0x002802AC slot 0x144
        // the branch 97 in NPC_Reset: the presses of A/B/X/Y while he talked
        s32 vf_0x148(u32* index, u32 param) override; // 0x00280384 slot 0x148
        // the branch 100 in NPC_Reset: SvPlayerFlags::unk_0x0_0
        s32 vf_0x154(u32* index, u32 param) override; // 0x002804DC slot 0x154

        // the events and branches of the flows
        s32 EventReset(u16 param0, u16 param1); // 0x002808D0
        s32 EventGreet(u16 param0, u16 param1); // 0x00280E2C
        s32 BranchGreet(u32* index, u32 param); // 0x00280D1C
        // the steps of the events (over several frames with GetEventState; script::IFlowRecept::Result)
        s32 EventAppear(); // 0x0027FE84
        s32 EventDive(); // 0x0027FF94
        s32 EventExit(); // 0x002805FC
        s32 EventPlSelectAppear(); // 0x0028074C
        s32 EventPlSelectExit(); // 0x00280B24
        // the events of ModulePlSelect (it calls this for the event nodes of its flow)
        s32 OnPlayerSelectEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00280D44
        // the hook of EVENT_RESET_COUNT_PRESSES: the presses are counted until the branch 97 came
        bool UpdatePressCount(); // 0x00280AC4
        // (inline) m_Name from the table of the special characters
        DECOMP_ALWAYS_INLINE void LoadName();
        // (inline) LoadName, then the name of the jump
        DECOMP_ALWAYS_INLINE void SetName();
        // (inline) the talk ends (if it may)
        void QuitTalk(bool isNext);

        static FlowEntry<EventFunc> s_EventEntries[2];
        static FlowTable<EventFunc> s_EventTable;
        static FlowEntry<BranchFunc> s_BranchEntries[1];
        static FlowTable<BranchFunc> s_BranchTable;
        static ExeHookFunc<TalkRecept> s_PressHook;

        bool m_Unknown275;   // 0x275 (set while the state 1 runs)
        u32 m_PressCount;    // 0x278 the presses of A/B/X/Y (EVENT_RESET_COUNT_PRESSES)
        bool m_IsCountDone;  // 0x27C the branch 97 came: the counting ends
        u8 m_Unknown27D;     // 0x27D BsNpcMgr::s_State.unk02 (the branch 96 of NPC_Reset_Greet: 0 or 1)
    };

    // the states (s_States; the names say what a state does)
    enum State
    {
        STATE_PL_SELECT = 0,    // on the stage PlayerSelect (NpcAction state 0)
        STATE_TALK = 1,         // he talks to the player (AcNpc::OrderTalk)
        STATE_WAIT = 2,         // he waits until the player comes near the house
        STATE_END = 3,          // after the talk (NpcAction state 27)
        STATE_NUM = 4,
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (AcNpcSpResetsan::*begin)();
        void (AcNpcSpResetsan::*update)();
    };

    // the steps of UpdateDive (m_DiveStep)
    enum DiveStep
    {
        DIVE_STEP_EXIT = 0,     // he digs down
        DIVE_STEP_WAIT = 1,     // DIVE_WAIT_FRAMES under the ground
        DIVE_STEP_APPEAR = 2,   // he comes up again
        DIVE_STEP_UP = 3,
    };

    // the frames of the fade of the shadow and of the model
    static const s32 FADE_FRAMES = 20;
    // the frames under the ground (UpdateDive)
    static const s32 DIVE_WAIT_FRAMES = 60;
    // the frames after he went under until he is gone
    static const s32 EXIT_FRAMES = 15;
    // the frame of the exit at which the music fades
    static const s32 EXIT_MUSIC_FRAME = 12;
    // the mix of the music that fades at the exit in the town
    static const s32 EXIT_MUSIC_MIX = 52;
    // the name before the player met him the first time ("???")
    static const s32 NAME_UNKNOWN = STR_SPNPC_NAME_QUESTION_MARKS;

    AcNpcSpResetsan(); // 0x00281F34
    virtual ~AcNpcSpResetsan(); // 0x0028217C slot 0x00
    // 0x0028206C slot 0x04 (deleting dtor)
    oml::framework::Result Calc() override; // 0x00281DC0 slot 0x24
    // (only the slot of DemoActor; a copy that branches there)
    bool vf_0x4C(DemoActor* actor) override; // 0x0071B5D4 slot 0x4C
    bool StartInitialize() override; // 0x0010B071 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x0010B045 slot 0x7C
    bool EndInitialize() override; // 0x00280F2C slot 0x80
    // the flags and the delegates he has set are cleared again
    oml::framework::Result UpdateFinalize() override; // 0x0010B091 slot 0x88
    // the state after a talk
    void vf_0x11C() override; // 0x00281AD8 slot 0x11C
    void vf_0x120() override; // 0x00281820 slot 0x120
    // the bits 1 and 2 of the flags of the talk are cleared (in the town)
    void vf_0x124() override; // 0x002818F8 slot 0x124
    // the update of the state
    bool vf_0x144() override; // 0x00281824 slot 0x144

    // (inline) the state: its begin function
    DECOMP_ALWAYS_INLINE void ChangeState(u32 state)
    {
        m_State = state;
        (this->*s_States[state].begin)();
    }

    // he comes up (in the town at the side of the house of the player; on PlayerSelect next to the NPC of the module)
    void Appear(); // 0x00281110
    void UpdateAppear(); // 0x0028145C
    // (inline) he digs away
    DECOMP_ALWAYS_INLINE void BeginExit();
    void UpdateExit(); // 0x00281940
    // he digs down and comes up again (m_DiveStep)
    void UpdateDive(); // 0x00281548
    // (inline) the fade of the shadow and of the model (m_Fade / FADE_FRAMES)
    DECOMP_ALWAYS_INLINE void SetFade(s32 fade);

    // the begin and update functions of the states (s_States)
    void BeginStatePlSelect(); // 0x00281EFC
    void UpdateStatePlSelect(); // 0x00281F30
    void BeginStateTalk(); // 0x00281448
    void UpdateStateTalk(); // 0x0028181C
    void BeginStateWait(); // 0x00281B3C
    void UpdateStateWait(); // 0x00281C68
    void BeginStateEnd(); // 0x00281354
    void UpdateStateEnd(); // 0x00281544

    // the delegates of the menus (g_pUnknown950D9C / g_pUnknown950D98): nothing happens
    void OnMenuSave(); // 0x0028193C
    void OnMenuTab(); // 0x00281938
    // the parts of BeginStateEnd that UpdateFinalize calls (copies)
    void ClearSaveDelegate(); // 0x00281D5C
    void ClearTabDelegate(); // 0x00281D28
    void ClearPlayerFlag(); // 0x00281D90
    void ClearStrcFlag(); // 0x0028186C
    void ClearDemoFlag(); // 0x002818C8

    static StateFuncs s_States[STATE_NUM];
    // the houses of the players by the save number
    static const u8 s_HouseStructures[4];
    // the frames of the fade on PlayerSelect (m_PlSelectFade)
    static const s32 s_PlSelectFadeFrames;

    NpcResetModel m_Model;                          // 0x1DD4
    TalkRecept m_Recept;                            // 0x22D0
    u32 m_State;                                    // 0x2550 State
    sead::Delegate<AcNpcSpResetsan> m_SaveDelegate; // 0x2554 (OnMenuSave)
    sead::Delegate<AcNpcSpResetsan> m_TabDelegate;  // 0x2564 (OnMenuTab)
    ResetsanPlSelectNpc* m_pPlSelectNpc;            // 0x2574 (set by ModulePlSelect)
    nn::math::VEC3 m_HousePosition;                 // 0x2578 the house of the player (in front of the door)
    s32 m_ExitTimer;                                // 0x2584 the frames after he went under (EXIT_FRAMES)
    s32 m_Fade;                                     // 0x2588 0..FADE_FRAMES (UpdateDive: the frames under the ground)
    s32 m_MusicTimer;                               // 0x258C the frames of the exit (EXIT_MUSIC_FRAME)
    s16 m_PlSelectFade;                             // 0x2590 0..s_PlSelectFadeFrames (Calc)
    s16 m_DiveStep;                                 // 0x2592 DiveStep
    bool m_IsAppeared;                              // 0x2594 he has come up
    bool m_IsGone;                                  // 0x2595 he has gone
    bool m_IsDiveDone;                              // 0x2596 he has come up again (UpdateDive)
    bool m_IsPlayerSelect;                          // 0x2597 on the stage PlayerSelect
    bool m_IsSaveDelegateSet;                       // 0x2598 g_pUnknown950D9C is m_SaveDelegate
    bool m_IsTabDelegateSet;                        // 0x2599 g_pUnknown950D98 is m_TabDelegate
    bool m_IsPlayerFlagSet;                         // 0x259A the bit 4 of g_Byte0xAAEAD4 is set
    bool m_IsStrcFlagSet;                           // 0x259B BsStrcMgr::m_Unknown6ACD is set
    bool m_IsDemoFlagSet;                           // 0x259C demo::SetFlag2 was called
    bool m_IsPlSelectFadeIn;                        // 0x259D on PlayerSelect: he fades in (Calc), then he comes up
    bool m_IsTurnedAway;                            // 0x259E he comes up with his back to the player
};
ASSERT_OFFSET(AcNpcSpResetsan, m_Model, 0x1DD4);
ASSERT_OFFSET(AcNpcSpResetsan, m_Recept, 0x22D0);
ASSERT_OFFSET(AcNpcSpResetsan::TalkRecept, m_Unknown275, 0x275);
ASSERT_OFFSET(AcNpcSpResetsan::TalkRecept, m_PressCount, 0x278);
ASSERT_OFFSET(AcNpcSpResetsan::TalkRecept, m_IsCountDone, 0x27C);
ASSERT_OFFSET(AcNpcSpResetsan::TalkRecept, m_Unknown27D, 0x27D);
ASSERT_SIZE(AcNpcSpResetsan::TalkRecept, 0x280);
ASSERT_OFFSET(AcNpcSpResetsan, m_State, 0x2550);
ASSERT_OFFSET(AcNpcSpResetsan, m_SaveDelegate, 0x2554);
ASSERT_OFFSET(AcNpcSpResetsan, m_TabDelegate, 0x2564);
ASSERT_OFFSET(AcNpcSpResetsan, m_pPlSelectNpc, 0x2574);
ASSERT_OFFSET(AcNpcSpResetsan, m_HousePosition, 0x2578);
ASSERT_OFFSET(AcNpcSpResetsan, m_ExitTimer, 0x2584);
ASSERT_OFFSET(AcNpcSpResetsan, m_PlSelectFade, 0x2590);
ASSERT_OFFSET(AcNpcSpResetsan, m_IsAppeared, 0x2594);
ASSERT_OFFSET(AcNpcSpResetsan, m_IsTurnedAway, 0x259E);
ASSERT_SIZE(AcNpcSpResetsan, 0x25A0);
