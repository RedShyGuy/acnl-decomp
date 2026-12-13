#pragma once

#include "decomp.h"
#include <cstring>
#include "Bs/dBsHandItem.h"
#include "netgame/netgame_Api.h"
#include "Other/dBitFlag19.h"
#include "Other/dSeadParticleHandle.h"
#include "script/dIFlowRecept.h"
#include "script/dITalkRecept.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadIDelegateR.h"
#include "Sv/dSvFgName.h"

class AcNpc;
class DemoActor;
class SearchCandCore;
class SvStepInner;
struct SvMail;
struct SvMyDesign;
struct SvNpcRef;
struct SvPersonalId;
struct SvPlayer;
struct SvTownId;
namespace script {
class TalkPhrase;
struct TalkAttribute;
} // namespace script

// The talk of a NPC: it answers the talk messages and the flow charts of the NPC (names are ours). Several NPCs can take
// part in a talk: the one the player speaks to leads it.
// RTTI 13NpcTalkRecept @ 0x008CBA2C
// vtable 0x008EF3C8 (vptr 0x008EF3D0), offset_to_top 0, 80 entries
// vtable 0x008EF510 (vptr 0x008EF518), offset_to_top -124, 14 entries
class NpcTalkRecept : public ::script::ITalkRecept, public ::script::IFlowRecept
{
public:
    struct Event;

    // a function that runs in every frame while the message waits (until it returns true)
    // RTTI N13NpcTalkRecept15ExeHookFuncBaseE @ 0x008CD9A4
    class ExeHookFuncBase
    {
    public:
        virtual bool Execute(NpcTalkRecept* recept) = 0; // slot 0x00 (name is ours)
    };

    // a member function of the recept T as the function (member names are ours)
    template <typename T>
    class ExeHookFunc : public ExeHookFuncBase
    {
    public:
        typedef bool (T::*Func)();

        // (inline)
        explicit ExeHookFunc(Func func) : m_Func(func) {}
        ~ExeHookFunc() {}
        virtual bool Execute(NpcTalkRecept* recept) { return (static_cast<T*>(recept)->*m_Func)(); } // slot 0x00

        Func m_Func; // 0x4
    };

    // the other NPCs of a talk
    static const u32 PARTNER_NUM_MAX = 6;

    explicit NpcTalkRecept(AcNpc* npc); // 0x0023AF98
    NpcTalkRecept(); // (placeholder for the derived classes that are not decompiled yet)
    virtual ~NpcTalkRecept(); // 0x0023B2D8 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x0023B2C4 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    virtual void GetTag5_2(script::IWord* word); // 0x002373DC slot 0x24
    virtual void GetTag5_3(script::IWord* word); // 0x002373D8 slot 0x28
    virtual void GetWord228(script::WordKey<9, int>* words, u32 index); // 0x002377D4 slot 0x2C
    virtual void GetTag5_7(script::IWord* word); // 0x00231444 slot 0x30
    virtual void GetWord238(script::IWord* word); // 0x00231F58 slot 0x34
    virtual void GetTag5_12(script::IWord* word); // 0x00238A20 slot 0x38
    virtual void GetTag5_31(script::IWord* word, u32 index); // 0x00231448 slot 0x3C
    virtual void GetWord298(script::WordKey<9, int>* words, u32 index); // 0x002373D4 slot 0x40
    virtual s32 GetValue88(u8 gender); // 0x002373CC slot 0x88
    virtual void Slot94(); // 0x0023AD9C slot 0x94
    virtual void OnMessage(script::TalkLabel* message); // 0x00238190 slot 0x98
    virtual void OnMessageStart(script::TalkLabel* message); // 0x00231ADC slot 0x9C
    virtual void OnBegin(u8 value); // 0x00231170 slot 0xA0
    virtual void OnPageEnd(u8 value); // 0x0023158C slot 0xA4
    virtual void OnChoice(const script::ChoiceItem* item, s32 cursor); // 0x00237260 slot 0xA8
    virtual void OnEnd(); // 0x002372D4 slot 0xAC
    virtual bool ProcessTag2(const script::Tag* tag); // 0x0023182C slot 0xB0
    virtual bool ProcessTag3(const script::Tag* tag); // 0x0023105C slot 0xB4
    virtual void OnTag7_18(u8 a, u8 b, u16 c, u16 d); // 0x002384CC slot 0xC0
    virtual void OnTag11(const script::Tag* tag); // 0x0023AE64 slot 0xD8
    virtual void OnTag12(const script::Tag* tag); // 0x006041B4 slot 0xDC
    virtual void OnTag16(const script::Tag* tag); // 0x00231174 slot 0xE0
    virtual void OnTag13_0(const script::Tag* tag); // 0x00231F3C slot 0xE4
    virtual void OnTag13_4(const script::Tag* tag); // 0x002389EC slot 0xEC
    virtual void OnTag13_5(const script::Tag* tag); // 0x00238FA8 slot 0xF0
    virtual s32 GetMood(); // 0x007144E0 slot 0xF4
    virtual void GetVoices(sead::CheckedArray<u8, 4>* voices); // 0x007144F8 slot 0xF8
    virtual void vf_0xFC(); // 0x00230600 slot 0xFC | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x100(); // 0x00231918 slot 0x100 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x104(); // 0x00231450 slot 0x104 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x108(const Event* event); // 0x00237FD8 slot 0x108 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x10C(const Event* event); // 0x00237534 slot 0x10C | virtual slot, introduced by NpcTalkRecept
    // the state after a talk (the money windows are closed)
    virtual void vf_0x110(); // 0x00231454 slot 0x110 | virtual slot, introduced by NpcTalkRecept
    bool IsContinue() override; // 0x00231988 slot 0x114 | slot 0x18 of script::IFlowRecept
    // the voice of the NPC
    virtual u8 GetVoice(); // 0x007145A4 slot 0x118 (name is ours)
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // 0x00230708 slot 0x11C | slot 0x10 of script::IFlowRecept
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // 0x00230DF8 slot 0x120 | slot 0x0C of script::IFlowRecept
    void OnNode(const libms::FlowNode& node) override; // 0x0023AE78 slot 0x124 | slot 0x1C of script::IFlowRecept
    // a game of the talk is over
    virtual void vf_0x128(bool isLost); // 0x00239C30 slot 0x128 | virtual slot, introduced by NpcTalkRecept
    void OnFlowEnd() override; // 0x00230DEC slot 0x12C | slot 0x24 of script::IFlowRecept
    // the talk lets the recept go
    virtual void vf_0x130(); // 0x00230A70 slot 0x130 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x134(); // 0x0023144C slot 0x134 | virtual slot, introduced by NpcTalkRecept
    // the name of the NPC for the window (false: it stays)
    virtual bool GetName(script::WordFix<9>* name, u8* mode); // 0x00714590 slot 0x138 (name is ours)
    // after an error; true: the game goes back to the load
    virtual bool vf_0x13C(); // 0x00238720 slot 0x13C | virtual slot, introduced by NpcTalkRecept

    // m_Flags (bits of BitFlag19; the meanings of most bits are unknown)
    enum FlagBit
    {
        FLAG_FACE_TALK = 0,   // the face of the NPC talks in this frame (AcNpc::Calc)
        FLAG_UNKNOWN_1 = 1,   // AcNpc::vf_0x60
        FLAG_UNKNOWN_2 = 2,   // AcNpc::vf_0x58
        FLAG_UNKNOWN_3 = 3,
        FLAG_PLAYER_STAYS = 4, // the player does not walk nearer to take an item (ItemCtrl)
        FLAG_GAME = 5,        // the message has asked for a game (the tag 7/18)
        FLAG_GAME_FLOW = 6,   // the flow of the game runs
        FLAG_MONEY_7 = 7,     // the money window is shown (BsTimeBelWindow::HideMoney at the end)
        FLAG_MONEY_8 = 8,     // (the same)
        FLAG_BGM_MIX = 9,     // the talk has added the mix 34 of the music
        FLAG_USE_BGM_MIX = 10, // the talk adds the mix 34
        FLAG_CHECK = 11,      // StartMessageWithCheck waits for its check
        FLAG_CHECK_DONE = 12, // the check has ended: the next node ends its message
        FLAG_CHECK_CLOSE = 13, // the window of the check closes at the next node if it had no name
        FLAG_CHECK_NO_NAME = 14, // the window of the check has no name
        FLAG_RETURN_TO_LOAD = 15, // the game goes back to the load after the error (SvReturnToLoad)
        FLAG_QUEST_START = 16, // SE_SYS_QUEST_START at the end of the last page
        FLAG_QUEST_ACHIEVE = 17, // SE_SYS_QUEST_ACHIEVE at the end of the last page
        FLAG_KEEP_EMOTICON = 18, // the emotions go on at the next end of a message
    };

    // a save that runs while the talk waits (a check of TalkCtrl)
    // RTTI N13NpcTalkRecept19AsyncSaveHandleHookE @ 0x008CD9AC
    // vtable 0x008FB3F4 (vptr 0x008FB3FC), offset_to_top 0, 2 entries
    class AsyncSaveHandleHook : public ::sead::IDelegateR<bool>
    {
    public:
        typedef void (*Callback)(NpcTalkRecept* recept, u8 result);

        // (inline)
        AsyncSaveHandleHook() : m_pStep(NULL), m_pRecept(NULL), m_Result(0), m_pCallback(NULL), m_Step(0) {}
        virtual bool invoke(); // 0x00237928 slot 0x00

        SvStepInner* m_pStep;     // 0x04 the save
        NpcTalkRecept* m_pRecept; // 0x08
        u8 m_Result;              // 0x0C SvStepInner::m_Result
        Callback m_pCallback;     // 0x10 gets the result (NULL: a failed save ends the talk with its error)
        u32 m_Step;               // 0x14
    };

    // the begin and the end of a talk: the NPC turns to the player (or not), the talk runs, the emotions end, everything
    // is cleaned up
    struct TalkCtrl
    {
        enum State : u8
        {
            STATE_PREPARE_TURN = 0, // the NPC turns to the player before the talk
            STATE_PREPARE = 1,      // the NPC stands still before the talk
            STATE_TALK_TURN = 2,    // the NPC turns to the player and talks
            STATE_TALK = 3,         // the NPC talks
            STATE_NUM = 4,
            STATE_NONE = 4,
            STATE_READY = 5,        // the preparation is done
            STATE_RESET = 6,        // (m_NextState) back to STATE_NONE
        };
        // how the NPC looks at m_LookTarget
        enum LookKind : u8
        {
            LOOK_KIND_HEAD = 0, // with the head; the body only turns as far as it has to
            LOOK_KIND_BODY = 1, // the body turns to the target
            LOOK_KIND_NUM = 2,
            LOOK_KIND_NONE = 2,
        };
        enum LookTarget : u8
        {
            // 0..2: a partner of the leader
            LOOK_TARGET_LEADER = 3,
            LOOK_TARGET_PLAYER = 4, // the own player
            LOOK_TARGET_NONE = 5,
        };
        typedef void (TalkCtrl::*Func)();
        struct StateFuncs
        {
            Func begin;
            Func update;
        };

        explicit TalkCtrl(NpcTalkRecept* owner); // (inline)

        // a talk starts or runs (an inline function of the original; its copy lies in the shared code)
        DECOMP_NOINLINE bool IsActive() const; // 0x00714620
        // the talk starts; the NPC keeps its angle (isWait: it goes into its wait animation). false: another state waits
        bool StartTalk(bool isWait); // 0x0023A28C
        // the talk starts; the NPC turns to player with step
        bool StartTalkTurn(const DemoActor* player, s16 step); // 0x0023A2E0
        // the same for the preparation of the talk
        bool Prepare(bool isWait); // 0x0023A7BC
        bool PrepareTurn(const DemoActor* player, s16 step); // 0x0023A810
        void Update(); // 0x0023A864

        // the states
        void BeginTalk(); // 0x00239EEC
        void BeginTalkTurn(); // 0x00239F90
        void UpdateTalk(); // 0x0023A030
        void UpdateTalkTurn(); // 0x0023A130
        void BeginPrepare(); // 0x0023A4B8
        void BeginPrepareTurn(); // 0x0023A4E4
        void UpdatePrepare(); // 0x0023A524
        void UpdatePrepareTurn(); // 0x0023A530
        // the kinds of the look
        void BeginLookBody(); // 0x0023A338
        DECOMP_NOINLINE void UpdateLookBody(); // 0x0023A344
        void BeginLookHead(); // 0x0023A594
        DECOMP_NOINLINE void UpdateLookHead(); // 0x0023A5A0

        // the emotions of all NPCs of the talk end (false: none runs)
        DECOMP_NOINLINE bool EndEmoticons(); // 0x0023A9FC
        // the talk is over
        DECOMP_NOINLINE void End(); // 0x0023AAAC
        // m_NextState begins if no state runs
        DECOMP_NOINLINE void ApplyNextState(); // 0x0023AC3C
        // the messages run; at their end: the phase emoticonPhase (emotions run), checkPhase (m_pEndCheck) or End
        DECOMP_NOINLINE void UpdateMessages(u8 emoticonPhase, u8 checkPhase); // 0x0023ACCC

        // (inline)
        bool PrepareInline(bool isWait);
        bool PrepareTurnInline(const DemoActor* player, s16 step);
        void BeginCamera();
        bool IsEmoticonRunning() const;
        void WaitEndCheck();
        bool FindLookTarget(AcNpc** npc, DemoActor** actor) const;
        void LookHead(AcNpc* npc);
        void StartLookHead(u8 target);
        void StartLookBody(u8 target);
        void EndEmoticonsInline();

        static StateFuncs s_States[STATE_NUM];
        static StateFuncs s_Looks[LOOK_KIND_NUM];

        NpcTalkRecept* m_pOwner;                // 0x00
        sead::IDelegateR<bool>* m_pStartCheck;  // 0x04 the talk is prepared when it returns true (NULL: none)
        sead::IDelegateR<bool>* m_pEndCheck;    // 0x08 the talk ends when it returns true (NULL: at once)
        bool m_IsStartWaiting;                  // 0x0C m_pStartCheck has returned false
        u8 m_State;                             // 0x0D State
        u8 m_NextState;                         // 0x0E State (STATE_NONE: none)
        s16 m_Angle;                            // 0x10 the angle the NPC turns to
        s16 m_TurnStep;                         // 0x12
        bool m_IsCameraKept;                    // 0x14 the camera and the music do not change at the begin
        bool m_IsCameraKeptAtEnd;               // 0x15 the camera does not change at the end
        bool m_Unknown16;                       // 0x16
        bool m_IsWait;                          // 0x17 STATE_TALK begins with the wait animation
        bool m_Unknown18;                       // 0x18
        u8 m_Phase;                             // 0x19 of the state
        bool m_IsLookEnabled;                   // 0x1A
        bool m_IsLooking;                       // 0x1B the look has been requested
        u8 m_LookTarget;                        // 0x1C LookTarget
        u8 m_LookKind;                          // 0x1D LookKind
        f32 m_MorphFrames;                      // 0x20 of the wait animation
    };

    // an event of the flow that hands an item over (ItemCtrl)
    struct Event
    {
        enum Kind : u8
        {
            KIND_NPC_PASS = 23,         // the NPC gives the item to the player (or Target)
            KIND_PLAYER_PASS = 24,      // the player gives the item to the NPC (or Target)
            KIND_BUY = 25,              // the player gives bells and gets the item
            KIND_SELL = 26,             // the player gives the item and gets bells
            KIND_PLAYER_PUT_AWAY = 27,
            KIND_OPEN_PRESENT = 28,
            KIND_NPC_WEAR = 29,
            KIND_NPC_WEAR_30 = 30,      // (the same here)
            KIND_NPC_GIVE_BACK = 31,    // the NPC gives the item back that it holds
            KIND_NPC_EAT = 32,
            KIND_NPC_PUT_AWAY = 33,
            KIND_OPEN_PRESENT_34 = 34,  // (the same as KIND_OPEN_PRESENT here)
            KIND_EXCHANGE = 35,         // the item against ItemCtrl::m_NextItem
            KIND_NPC_PASS_MAIL = 36,
            KIND_PLAYER_PASS_MAIL = 37,
            KIND_UNKNOWN_38 = 38,       // (nothing happens)
            KIND_NPC_TAKE_OUT_MAIL = 39,
            KIND_PUT_AWAY_MAIL = 40,    // (only of the partner)
            KIND_NPC_TOWEL = 41,        // the NPC wipes its face
        };
        // the byte 1 of arg
        enum Variant
        {
            VARIANT_PUT_DOWN = 1,       // the item is put down between the two (BsHandItem::m_FreePosition)
            VARIANT_COFFEE = 2,
            VARIANT_PLANT = 4,          // the player plants the item (the tree of the prologue)
        };
        // the byte 2 of arg: who takes part
        enum Target
        {
            TARGET_PARTNER = 2,         // the partner gets the item
            TARGET_FROM_PARTNER = 3,    // the partner gives it to the player
            TARGET_EXCHANGE = 4,        // the NPC and the partner exchange their items
            TARGET_NOBODY = 5,          // the NPC only shows it
            TARGET_RECEIVE_ONLY = 6,    // the NPC holds it already, the player takes it
        };

        Event() : kind(KIND_NPC_PASS), arg(0) {}
        explicit Event(u8 eventKind) : kind(eventKind), arg(0) {}

        // (inline) the receiver keeps the item in its hands
        bool IsHold() const { return (arg & 0xFF) == 1; }
        u32 GetVariant() const { return (arg & 0xFF00) >> 8; }
        u32 GetTarget() const { return (arg & 0xFF0000) >> 16; }
        // the index of the partner
        u32 GetPartner() const { return arg >> 24; }
        void SetHold(bool isHold)
        {
            if (isHold) {
                arg = (arg & ~0xFF) | 1;
            }
        }
        void SetTarget(u32 target) { arg = (arg & ~0xFF0000) | target << 16; }
        void SetPartner(u32 partner)
        {
            if (partner < PARTNER_NUM_MAX) {
                arg = (arg & ~0xFF000000) | partner << 24;
            }
        }

        u8 kind; // 0x0 Kind
        u32 arg; // 0x4
    };

    // the hand-over of an item between the player, the NPC and a partner of the talk (BsHandItem draws the item)
    struct ItemCtrl
    {
        enum State : u16
        {
            STATE_PLAYER_PASS = 0, // the player holds the item out
            STATE_PLAYER_RECEIVE = 1, // the player takes it
            STATE_PLAYER_PUT_AWAY = 2,
            STATE_NPC_PASS = 3, // the NPC turns to the receiver and holds the item out
            STATE_NPC_RECEIVE = 4, // the NPC walks nearer and takes it
            STATE_NPC_RECEIVE_FROM_PARTNER = 5,
            STATE_NPC_PUT_AWAY = 6,
            STATE_NPC_EAT = 7,
            STATE_NPC_GIVE_BACK = 8,
            STATE_NPC_WEAR = 9, // the state 17 of NpcAction
            STATE_PARTNER_RECEIVE = 10,
            STATE_PARTNER_PUT_AWAY = 11,
            STATE_PARTNER_EAT = 12,
            STATE_PLAYER_PASS_MAIL = 13,
            STATE_PLAYER_RECEIVE_MAIL = 14,
            STATE_PLAYER_PUT_AWAY_MAIL = 15,
            STATE_NPC_PUT_DOWN_MAIL = 16, // the NPC puts it down, the player takes it
            STATE_NPC_RECEIVE_MAIL = 17,
            STATE_NPC_PUT_AWAY_MAIL = 18,
            STATE_NPC_TAKE_OUT_MAIL = 19, // the NPC takes it out and puts it down
            STATE_PARTNER_RECEIVE_MAIL = 20,
            STATE_PARTNER_PUT_AWAY_MAIL = 21,
            STATE_PARTNER_PASS = 22,
            STATE_NPC_TOWEL = 23, // the NPC turns away and wipes its face
            STATE_NPC_COFFEE = 24, // the NPC puts a coffee down
            STATE_PLAYER_PLANT = 25, // the player plants the tree
            STATE_NUM = 26,
            STATE_NONE = 26,
        };
        typedef bool (ItemCtrl::*Func)(NpcTalkRecept* owner, const Event* event);
        struct StateFuncs
        {
            Func begin; // (false: the state does not change)
            Func update; // (true: the hand-over is over)
        };

        // (inline)
        ItemCtrl()
            : m_Item(SvFgName::s_Empty), m_NextItem(SvFgName::s_Empty), m_Wrap(0), m_NextWrap(0), m_Unknown24(103),
              m_State(STATE_NONE), m_Step(0), m_Count(0), m_Timer(0), m_Angle(0), m_IsFish(false), m_IsItemDone(false),
              m_pDrawer(NULL)
        {
        }

        // a step of the event (drawer: draws something else instead of the item); script::IFlowRecept::Result
        s32 Update(NpcTalkRecept* owner, const Event* event, BsHandItem::Drawer* drawer); // 0x002367F8
        // (Update with an event of their own; partner: the index of the partner; the last number is not used)
        s32 PutAwayPartner(NpcTalkRecept* owner, u32 partner, u32 unused, BsHandItem::Drawer* drawer); // 0x002324D8
        s32 PassToPartner(NpcTalkRecept* owner, bool isHold, u32 partner, u32 unused, BsHandItem::Drawer* drawer); // 0x002337D8
        s32 ExchangeWithPartner(NpcTalkRecept* owner, u32 partner, u32 unused, BsHandItem::Drawer* drawer); // 0x00233838
        s32 PassFromPartner(NpcTalkRecept* owner, u32 partner, u32 unused, BsHandItem::Drawer* drawer); // 0x002352C4

        DECOMP_NOINLINE void SetState(u32 state, NpcTalkRecept* owner, const Event* event); // 0x00232008
        // the item in the hand changes
        void SetWrap(NpcTalkRecept* owner, u8 wrap); // 0x0023205C
        void SetItem(NpcTalkRecept* owner, const SvFgName* item, u8 wrap); // 0x00232090

        // the states
        bool BeginPlayerPass(NpcTalkRecept* owner, const Event* event); // 0x00233870
        bool UpdatePlayerPass(NpcTalkRecept* owner, const Event* event); // 0x00233C9C
        bool BeginPlayerReceive(NpcTalkRecept* owner, const Event* event); // 0x002327C8
        bool UpdatePlayerReceive(NpcTalkRecept* owner, const Event* event); // 0x00232EA0
        bool BeginPlayerPutAway(NpcTalkRecept* owner, const Event* event); // 0x0023450C
        bool UpdatePlayerPutAway(NpcTalkRecept* owner, const Event* event); // 0x00234984
        bool BeginNpcPass(NpcTalkRecept* owner, const Event* event); // 0x00232510
        bool UpdateNpcPass(NpcTalkRecept* owner, const Event* event); // 0x00232A78
        bool BeginNpcReceive(NpcTalkRecept* owner, const Event* event); // 0x002320DC
        bool UpdateNpcReceive(NpcTalkRecept* owner, const Event* event); // 0x00232228
        bool BeginNpcReceiveFromPartner(NpcTalkRecept* owner, const Event* event); // 0x00235D24
        bool UpdateNpcReceiveFromPartner(NpcTalkRecept* owner, const Event* event); // 0x00235ED0
        bool BeginNpcPutAway(NpcTalkRecept* owner, const Event* event); // 0x00233394
        bool UpdateNpcPutAway(NpcTalkRecept* owner, const Event* event); // 0x002334EC
        bool BeginNpcEat(NpcTalkRecept* owner, const Event* event); // 0x00234450
        bool UpdateNpcEat(NpcTalkRecept* owner, const Event* event); // 0x002348D0
        bool BeginNpcGiveBack(NpcTalkRecept* owner, const Event* event); // 0x00233468
        bool UpdateNpcGiveBack(NpcTalkRecept* owner, const Event* event); // 0x00233714
        bool BeginNpcWear(NpcTalkRecept* owner, const Event* event); // 0x00231F5C
        bool UpdateNpcWear(NpcTalkRecept* owner, const Event* event); // 0x00231FA8
        bool BeginPartnerReceive(NpcTalkRecept* owner, const Event* event); // 0x002328F4
        bool UpdatePartnerReceive(NpcTalkRecept* owner, const Event* event); // 0x002330BC
        bool BeginPartnerPutAway(NpcTalkRecept* owner, const Event* event); // 0x00234564
        bool UpdatePartnerPutAway(NpcTalkRecept* owner, const Event* event); // 0x00234A04
        bool BeginPartnerEat(NpcTalkRecept* owner, const Event* event); // 0x00235D88
        bool UpdatePartnerEat(NpcTalkRecept* owner, const Event* event); // 0x002360F8
        bool BeginPlayerPassMail(NpcTalkRecept* owner, const Event* event); // 0x00235E60
        bool UpdatePlayerPassMail(NpcTalkRecept* owner, const Event* event); // 0x002361A4
        bool BeginPlayerReceiveMail(NpcTalkRecept* owner, const Event* event); // 0x00234814
        bool UpdatePlayerReceiveMail(NpcTalkRecept* owner, const Event* event); // 0x00234FA0
        bool BeginPlayerPutAwayMail(NpcTalkRecept* owner, const Event* event); // 0x002363CC
        bool UpdatePlayerPutAwayMail(NpcTalkRecept* owner, const Event* event); // 0x002364E8
        bool BeginNpcPutDownMail(NpcTalkRecept* owner, const Event* event); // 0x00234630
        bool UpdateNpcPutDownMail(NpcTalkRecept* owner, const Event* event); // 0x00234B40
        bool BeginNpcReceiveMail(NpcTalkRecept* owner, const Event* event); // 0x00233414
        bool UpdateNpcReceiveMail(NpcTalkRecept* owner, const Event* event); // 0x002335D4
        bool BeginNpcPutAwayMail(NpcTalkRecept* owner, const Event* event); // 0x002352FC
        bool UpdateNpcPutAwayMail(NpcTalkRecept* owner, const Event* event); // 0x00235418
        bool BeginNpcTakeOutMail(NpcTalkRecept* owner, const Event* event); // 0x0023536C
        bool UpdateNpcTakeOutMail(NpcTalkRecept* owner, const Event* event); // 0x002354B4
        bool BeginPartnerReceiveMail(NpcTalkRecept* owner, const Event* event); // 0x00234834
        bool UpdatePartnerReceiveMail(NpcTalkRecept* owner, const Event* event); // 0x002350C4
        bool BeginPartnerPutAwayMail(NpcTalkRecept* owner, const Event* event); // 0x0023641C
        bool UpdatePartnerPutAwayMail(NpcTalkRecept* owner, const Event* event); // 0x0023652C
        bool BeginPartnerPass(NpcTalkRecept* owner, const Event* event); // 0x002339E8
        bool UpdatePartnerPass(NpcTalkRecept* owner, const Event* event); // 0x002340B8
        bool BeginNpcTowel(NpcTalkRecept* owner, const Event* event); // 0x00236610
        bool UpdateNpcTowel(NpcTalkRecept* owner, const Event* event); // 0x00236694
        bool BeginNpcCoffee(NpcTalkRecept* owner, const Event* event); // 0x002357AC
        bool UpdateNpcCoffee(NpcTalkRecept* owner, const Event* event); // 0x00235894
        bool BeginPlayerPlant(NpcTalkRecept* owner, const Event* event); // 0x00235844
        bool UpdatePlayerPlant(NpcTalkRecept* owner, const Event* event); // 0x00235BB0

        // (inline)
        void SetItemInline(const SvFgName& item, u8 wrap);
        void TakeNextItem();
        void SetDefaultItem(SvFgName::ID item);
        void UpdateIsFish();
        void ResetStep();
        void NextStep();
        void StartHand(AcNpc* npc, u8 state, f32 scale, u8 holdKind);
        void StartHand2(AcNpc* npc, AcNpc* npc2, u8 state, u8 holdKind);
        u8 GetHoldKind() const;
        u32 GetPlayerKind() const;
        bool UpdatePlayerPickUp(AcNpc* npc);

        static StateFuncs s_States[STATE_NUM];

        SeadParticleHandle m_Particle;  // 0x00 (STATE_NPC_EAT)
        SvFgName m_Item;                // 0x18
        SvFgName m_NextItem;            // 0x1C the item that is handed over after m_Item
        u8 m_Wrap;                      // 0x20 BsHandItem::Item::Wrap of m_Item
        u8 m_NextWrap;                  // 0x21
        s32 m_Unknown24;                // 0x24 (103)
        u16 m_State;                    // 0x28 State
        u16 m_Step;                     // 0x2A of the state
        u16 m_Count;                    // 0x2C the items that have been put away
        u16 m_Timer;                    // 0x2E
        s16 m_Angle;                    // 0x30 (STATE_NPC_TOWEL)
        bool m_IsFish;                  // 0x32 a fish or sea creature: held with both hands (other animations)
        bool m_IsItemDone;              // 0x33 m_Item is cleared at the end
        BsHandItem::Drawer* m_pDrawer;  // 0x34 (only during Update)
    };

    // the other NPCs of the talk (a vector with its storage)
    struct PartnerList
    {
        PartnerList() : m_pBegin(m_Storage), m_pEnd(m_Storage), m_Capacity(PARTNER_NUM_MAX) {}

        s32 GetNum() const { return m_pEnd - m_pBegin; }
        void Clear() { m_pEnd = m_pBegin; }
        // (inline; name is ours) the recept is added if there is room
        void PushBack(NpcTalkRecept* recept)
        {
            if (m_Capacity > static_cast<u32>(GetNum())) {
                if (m_pEnd != NULL) {
                    *m_pEnd = recept;
                }
                m_pEnd++;
            }
        }

        NpcTalkRecept** m_pBegin;           // 0x00
        NpcTalkRecept** m_pEnd;             // 0x04
        u32 m_Capacity;                     // 0x08
        NpcTalkRecept* m_Storage[PARTNER_NUM_MAX]; // 0x0C
    };

    typedef void (NpcTalkRecept::*PageEndFunc)(u8 value);
    typedef void (NpcTalkRecept::*ChoiceFunc)(const script::ChoiceItem* item, s32 cursor);
    // a text may be picked / the picked texts are changed
    typedef bool (*TextFilter)(const script::TalkAttribute* attribute, s32 index);
    typedef void (*TextCallback)(SearchCandCore* cand);

    // the handlers of the branches and events of the flows of the games by the name of the flow
    typedef s32 (NpcTalkRecept::*BranchFunc)(u32* index, const libms::FlowNodeBranch& node);
    typedef s32 (NpcTalkRecept::*EventFunc)(libms::Flow* flow, const libms::FlowNodeEvent& node);
    template <typename TFunc>
    struct FlowHandler
    {
        template <u32 N>
        FlowHandler(const char (&flowName)[N], TFunc handler) : name(flowName), length(N), func(handler)
        {
        }

        const char* name; // 0x0
        u32 length;       // 0x4 of the name with its end
        TFunc func;       // 0x8
    };
    template <typename TFunc>
    struct FlowHandlerTable
    {
        template <u32 N>
        explicit FlowHandlerTable(const FlowHandler<TFunc> (&entries)[N]) : handlers(entries), num(N), defaultFunc(NULL)
        {
        }

        // (inline) the handler of the flow name
        TFunc Find(const char* name) const
        {
            for (u32 i = 0; i < num; i++) {
                if (std::strncmp(handlers[i].name, name, handlers[i].length) == 0) {
                    return handlers[i].func;
                }
            }
            return defaultFunc;
        }

        const FlowHandler<TFunc>* handlers; // 0x0
        u32 num;                            // 0x4
        TFunc defaultFunc;                  // 0x8
    };

    // m_Game
    enum Game
    {
        GAME_JANKEN = 0, // rock-paper-scissors
        GAME_QUIZ = 1,
        GAME_ATCH = 2,   // look away
    };
    // m_ErrorState
    enum ErrorState : u8
    {
        ERROR_STATE_NONE = 0,
        ERROR_STATE_SET = 1,   // an error waits
        ERROR_STATE_CLOSE = 2, // the message closes
        ERROR_STATE_FLOW = 3,  // the flow ends
        ERROR_STATE_SHOWN = 4, // the message of the error was started
    };
    // m_BellsTiming: when the bells of the player change
    enum BellsTiming : u16
    {
        BELLS_TIMING_PASS = 0,    // vf_0x108
        BELLS_TIMING_RECEIVE = 1, // vf_0x10C
        BELLS_TIMING_NONE = 2,
    };
    static const u32 SPEAKER_NONE = 8;
    static const u32 MOOD_NONE = 6;

    // the messages (or the flow) of the talk start
    void StartMessages(); // 0x00230AF4
    // another NPC joins the talk (false: there are too many)
    bool AddPartner(NpcTalkRecept* partner); // 0x00239C34
    // the flow "NNPC_<name>"
    void SetFlow(const char* name); // 0x00237788
    // the camera looks at the NPC (isFocus), the music gets quieter
    void StartCamera(bool isFocus); // 0x00231ED4
    void ShowNpc(); // 0x0023191C
    void Func238B8C(bool on); // 0x00238B8C (the flags 1 and 2 of the NPC)
    void ShowMoney(); // 0x00231CE0
    void SetUnknown208(u32 value); // 0x0023AE68
    // the name of the NPC for the next window / the same for a message that runs / for the speaker / none
    void UpdateName(); // 0x002314E0
    void SetJumpName(); // 0x00237604
    void SetJumpSpeakerName(); // 0x00238CB0
    void ClearJumpName(); // 0x00237B68
    // who speaks the next message: 0 the other one, 1 this NPC, 2..7 a partner (SPEAKER_NONE: nobody changes)
    DECOMP_NOINLINE void SetNextSpeaker(u32 speaker); // 0x002375C4

    // (events of the flows) the message number of file; before it a message waits until check returns true (isNoName: in
    // a window without a name; isClose: which closes after it; waitIcon: TalkSystem::SetWaitIcon)
    DECOMP_NOINLINE s32 StartMessageWithCheck(s32 number, const char* file, sead::IDelegateR<bool>* check, bool isNoName,
                                              bool isClose, u8 waitIcon); // 0x00236C00
    // the check: the other players are ready (none without other players) / the save step is done
    s32 StartMessageSync(s32 number, const char* file, bool isNoName, bool isClose); // 0x00238068
    s32 StartMessageWithSave(s32 number, const char* file, SvStepInner* step, bool isNoName, bool isClose); // 0x0023897C

    // the error message number of file ends the talk (false: there is one) / the error without a message
    bool SetError(const sead::SafeStringBase<char>& file, s32 number); // 0x00238314
    bool SetError(); // 0x00238350
    // the same, the running message is ended at once
    bool Abort(const sead::SafeStringBase<char>& file, s32 number); // 0x00239144
    bool Abort(); // 0x00239248

    // the words of the messages (false: there is no talk)
    bool SetNumberWord(s32 value, u32 index, u32 a, u32 b); // 0x00230C80
    bool SetNumberWord(s32 value, u32 index, u32 digits); // 0x002371DC
    bool SetStringWord(const char* name, s32 number, u32 index, u32 subIndex); // 0x00230D14
    bool SetWord(const script::IWord& word, u32 index, u32 subIndex); // 0x00230DA4
    bool SetTag5_32(const script::IWord& word, u32 index); // 0x0023154C
    bool SetTag4_19(u32 value, u32 index); // 0x00231930
    bool SetDesignWord(const SvMyDesign* design); // 0x0023838C
    bool SetFashionLooksWord(u32 looks); // 0x00238FB4
    bool SetDreamAddress(); // 0x00239354
    bool SetStructureWord(u8 structure, u32 index); // 0x002393CC
    bool SetVillagerWord(const SvNpcRef* villager, u32 index); // 0x00239468
    bool SetPublicWorkWord(u8 publicWork, u32 index); // 0x00239538
    bool SetPublicWorkName(u8 publicWork, u32 index); // 0x002395D4
    bool SetItemWord(const SvFgName* item, u32 index); // 0x002396B4
    bool SetTownVillagerWord(s32 villager, u32 index); // 0x00239730
    bool SetVillagerIdWord(u16 villagerId, u32 index); // 0x0023981C
    bool SetTownWord(const SvTownId* town, u32 index); // 0x002398C8
    bool SetModelNameWord(const char* model, u32 index); // 0x00239944
    bool SetImpressionWord(const SvPersonalId* person, s32 number, u32 index); // 0x00239CF4
    bool SetImpressionWord(const SvPlayer* player, u32 index); // 0x00239DA8
    bool SetPlayerWord(const SvPersonalId* person, u32 index); // 0x00239E68

    // the message waits for an item event (target: Event::Target, 7 for none) / for the window for a name
    // (PAGE_END_* of OnPageEnd)
    bool StartItemEvent(u8 kind, u32 target, bool isHold); // 0x002399C0
    bool OpenNameWindow(u8 value); // 0x00239A90

    // the hooks
    bool UpdateItem(); // 0x00239054
    bool UpdateLetter(); // 0x00238BC4
    bool UpdateNameWindow(); // 0x002390DC
    bool UpdateJanken(); // 0x002373E0
    bool UpdateAtch(); // 0x00237470
    bool UpdateError(); // 0x00238588

    // the games
    DECOMP_NOINLINE static bool StartAtch(AcNpc* npc); // 0x00238440
    DECOMP_NOINLINE bool StartAtchHook(); // 0x0023846C
    void OnQuizPageEnd(u8 value); // 0x0023768C
    void OnQuizQuestion(u8 value); // 0x00238A24
    void OnQuizChoice(const script::ChoiceItem* item, s32 cursor); // 0x0023873C
    DECOMP_NOINLINE s32 OnGameEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00238D38
    s32 EventJanken(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00231D14
    s32 EventAtch(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00231DA8
    s32 Branch96Janken(u32* index, const libms::FlowNodeBranch& node); // 0x00237BC8
    s32 Branch96Atch(u32* index, const libms::FlowNodeBranch& node); // 0x00237CD8
    s32 Branch97Janken(u32* index, const libms::FlowNodeBranch& node); // 0x00237D3C
    s32 Branch97Atch(u32* index, const libms::FlowNodeBranch& node); // 0x00237F88

    // (inline functions of the original whose copies lie in the shared code; names are ours)
    u8 GetMoodValue() const; // 0x00714598
    bool HasMood() const; // 0x007145AC
    const sead::FixedSafeString<32>* GetFlowName() const; // 0x007145C0
    const sead::FixedSafeString<32>* GetMessageFile() const; // 0x007145F8

    // (inline) the NPCs of the talk: 0 this one, then the partners
    s32 GetMemberNum() const { return m_Partners.GetNum() + 1; }
    NpcTalkRecept* GetMember(s32 index) { return index == 0 ? this : m_Partners.m_pBegin[index - 1]; }
    // (inline) the NPC is free again after a talk
    void Release();
    // (inline) the NPC takes part in a talk
    void Join();
    // (inline) the bells of m_BellsDiff / the running message ends, then the error is shown / SetVillagerIdWord
    void ApplyBells();
    void CloseForError();
    bool SetVillagerIdWordInline(u16 villagerId, u32 index);
    // (inline) hook runs until it returns true (false: another one runs)
    bool SetHook(ExeHookFuncBase* hook)
    {
        if (m_pHook != NULL) {
            return false;
        }
        m_pHook = hook;
        m_pHookRecept = this;
        return true;
    }
    // (inline) the words of the talk (NULL: no talk)
    script::TalkPhrase* GetPhrase() const;
    // (inline) the step of the event that waits (of the leader of the talk)
    u32 GetEventState() const { return m_pLeader != NULL ? m_pLeader->m_EventState : m_EventState; }
    void SetEventState(u32 state)
    {
        if (m_pLeader != NULL) {
            m_pLeader->m_EventState = state;
        } else {
            m_EventState = state;
        }
    }
    void NextEventState()
    {
        if (m_pLeader != NULL) {
            m_pLeader->m_EventState++;
        } else {
            m_EventState++;
        }
    }

    // the recept whose check runs (StartMessageWithCheck)
    static NpcTalkRecept* s_pCheckRecept;
    static ExeHookFunc<NpcTalkRecept> s_ItemHook;
    static ExeHookFunc<NpcTalkRecept> s_LetterHook;
    static ExeHookFunc<NpcTalkRecept> s_NameWindowHook;
    static ExeHookFunc<NpcTalkRecept> s_JankenHook;
    static ExeHookFunc<NpcTalkRecept> s_AtchHook;
    static ExeHookFunc<NpcTalkRecept> s_ErrorHook;

    AcNpc* m_pNpc;                              // 0x0F0
    TalkCtrl m_TalkCtrl;                        // 0x0F4
    ItemCtrl m_ItemCtrl;                        // 0x118
    Event m_Event150;                           // 0x150
    ExeHookFuncBase* m_pHook;                   // 0x158 (the talk does not end while it is set)
    NpcTalkRecept* m_pHookRecept;               // 0x15C
    TextFilter m_pTextFilter;                   // 0x160 (NULL: none)
    TextCallback m_pTextCallback;               // 0x164 called once (NULL: none)
    AsyncSaveHandleHook m_SaveHook;             // 0x168
    sead::FixedSafeString<32> m_ErrorFile;      // 0x180 the message of the error (empty: none)
    s32 m_ErrorMessage;                         // 0x1AC (-1: none)
    u32 m_Game;                                 // 0x1B0 Game
    u32 m_GameWinNum;                           // 0x1B4 the wins that end the game
    s32 m_WinMessage;                           // 0x1B8 the message of m_GameFile after a won game
    s32 m_LoseMessage;                          // 0x1BC after a lost one
    sead::FixedSafeString<32> m_GameFile;       // 0x1C0
    u16 m_GameValue;                            // 0x1EC the hand of the NPC, the answer, the direction of the player
    u16 m_GameValue2;                           // 0x1EE the direction of the NPC
    u8 m_GameCount;                             // 0x1F0
    u8 m_WinCount;                              // 0x1F1
    u8 m_LoseCount;                             // 0x1F2
    PageEndFunc m_pPageEndFunc;                 // 0x1F4 called once at the next end of a page (NULL: none)
    ChoiceFunc m_pChoiceFunc;                   // 0x1FC called once at the next choice (NULL: none)
    s32 m_Unknown204;                           // 0x204 (-1)
    u32 m_Unknown208;                           // 0x208
    bool m_IsStarted;                           // 0x20C the first message has been requested without a flow
    bool m_Unknown20D;                          // 0x20D
    bool m_Unknown20E;                          // 0x20E
    u8 m_ErrorState;                            // 0x20F ErrorState
    u8 m_IsCheckDone;                           // 0x210 (StartMessageWithCheck)
    u16 m_CheckTimer;                           // 0x212 the message of the check stays so long
    u32 m_NextSpeaker;                          // 0x214 SetNextSpeaker
    u32 m_Mood;                                 // 0x218 of the speech sounds (MOOD_NONE: the default)
    s32 m_BellsDiff;                            // 0x21C the bells the player gets or pays
    u16 m_BellsTiming;                          // 0x220 BellsTiming
    u8 m_FlowFlags[2];                          // 0x222 (bits; the flow events 68/69 and the branch 148)
    BitFlag19 m_Flags;                          // 0x224 FlagBit
    PartnerList m_Partners;                     // 0x228 (of the leader)
    NpcTalkRecept* m_pLeader;                   // 0x24C the NPC that leads the talk (NULL: no talk)
    NpcTalkRecept* m_pSpeaker;                  // 0x250 the NPC that speaks
    NpcTalkRecept* m_pLookRecept;               // 0x254 the NPC the tag 16 makes look
    netgame::PlayerNo m_TalkPlayer;             // 0x258 the player who talks to the NPC
    SvMail* m_pMail;                            // 0x25C the letter that is shown (UpdateLetter)
};
ASSERT_SIZE(NpcTalkRecept::TalkCtrl, 0x24);
ASSERT_SIZE(NpcTalkRecept::ItemCtrl, 0x38);
ASSERT_OFFSET(NpcTalkRecept, m_TalkCtrl, 0xF4);
ASSERT_OFFSET(NpcTalkRecept, m_Event150, 0x150);
ASSERT_OFFSET(NpcTalkRecept, m_SaveHook, 0x168);
ASSERT_OFFSET(NpcTalkRecept, m_GameFile, 0x1C0);
ASSERT_OFFSET(NpcTalkRecept, m_pPageEndFunc, 0x1F4);
ASSERT_OFFSET(NpcTalkRecept, m_Unknown20D, 0x20D);
ASSERT_OFFSET(NpcTalkRecept, m_Flags, 0x224);
ASSERT_OFFSET(NpcTalkRecept, m_pLeader, 0x24C);
ASSERT_OFFSET(NpcTalkRecept, m_TalkPlayer, 0x258);
ASSERT_SIZE(NpcTalkRecept, 0x260);
