#pragma once

#include "decomp.h"
#include "Bs/dBsHandItem.h"
#include "Bs/dBsNpcMgr.h"
#include "Npc/dNpcTalkRecept.h"
#include "Sv/dSvFgName.h"

namespace sead {
class Heap;
} // namespace sead

// The talk of a NPC of a demo (AcNpcDemoDollBase). The sequence of a demo is a list of commands for its NPCs (walk, turn, look,
// hand an item over, ...) that the events of the flow run (class name after the RTTI, all other names are ours).
// RTTI 21NpcDemoDollTalkRecept @ 0x008CCD24
// vtable 0x008F63D4 (vptr 0x008F63DC), offset_to_top 0, 87 entries
// vtable 0x008F6538 (vptr 0x008F6540), offset_to_top -124, 14 entries
class NpcDemoDollTalkRecept : public ::NpcTalkRecept
{
public:
    typedef BsNpcMgr::Vector<AcNpc*> NpcList;

    // an item is handed from one NPC to another one (the NPCs by their index in the list)
    struct ItemEvent
    {
        u16 kind;     // 0x0 NpcTalkRecept::Event::Kind
        u8 isHold;    // 0x2 the receiver keeps the item in its hands
        u8 giver;     // 0x3
        u8 receiver;  // 0x4
        u8 handIndex; // 0x5 the item of BsHandItem
    };

    // a command of the sequence; the NPCs by their index in the list (a command for a missing NPC is skipped)
    struct Command
    {
        enum Kind
        {
            KIND_WAIT = 0,
            KIND_WALK = 1,         // to the unit
            KIND_PLACE = 2,        // the NPC is put on the unit
            KIND_TURN = 3,         // to the angle
            KIND_TURN_TO_NPC = 4,
            KIND_FACE = 5,         // the two turn to each other
            KIND_LOOK = 6,         // with the head (at itself: at nothing)
            KIND_CLOSE_TALK = 7,
            KIND_ITEM = 8,
            KIND_END_ITEM = 9,     // the item of BsHandItem is gone
            KIND_EMOTICON = 10,
            KIND_STATE = 11,       // the NPC waits (isWait 1), else the state 27 of NpcAction
            KIND_CUSTOM = 12,      // RunCustomCommand
        };
        struct Place
        {
            u8 npc;    // 0x0
            u8 x;      // 0x1 the unit
            u8 z;      // 0x2
            u16 angle; // 0x4 (KIND_PLACE)
        };
        struct Turn
        {
            u8 npc;    // 0x0
            u16 angle; // 0x2
        };
        struct Pair
        {
            u8 npc;    // 0x0
            u8 target; // 0x1
        };
        struct EndItem
        {
            u8 npc;       // 0x0
            u8 handIndex; // 0x1
        };
        struct Emoticon
        {
            u16 npc;      // 0x0
            u16 emoticon; // 0x2
        };
        struct State
        {
            u16 npc;   // 0x0
            u8 isWait; // 0x2
        };
        union Args
        {
            u16 frames;
            Place place;
            Turn turn;
            Pair pair;
            ItemEvent item;
            EndItem endItem;
            Emoticon emoticon;
            State state;
            u32 custom[2];
        };

        u8 kind;   // 0x0 Kind
        Args args; // 0x4
    };

    // a list of commands
    struct CommandRange
    {
        const Command* begin; // 0x0
        const Command* end;   // 0x4
    };

    // the hand-over of an item between two NPCs (like NpcTalkRecept::ItemCtrl)
    struct DollItemCtrl
    {
        enum State
        {
            STATE_PASS = 0, // the giver turns to the receiver and holds the item out
            STATE_RECEIVE = 1,
            STATE_PUT_AWAY = 2,
            STATE_PASS_COFFEE = 3, // the giver puts the coffee down
            STATE_RECEIVE_COFFEE = 4,
            STATE_NUM = 5,
            STATE_NONE = 5,
        };
        typedef bool (DollItemCtrl::*Func)(NpcDemoDollTalkRecept* owner, const ItemEvent* event);
        struct StateFuncs
        {
            Func begin;  // (false: the state does not change)
            Func update; // (true: the hand-over is over)
        };

        // (inline)
        DollItemCtrl()
            : m_Item(SvFgName::s_Empty), m_NextItem(SvFgName::s_Empty), m_Wrap(0), m_NextWrap(0), m_UnknownC(0),
              m_State(STATE_PASS), m_Step(0), m_Count(0), m_Timer(0), m_IsFish(false), m_IsItemDone(false), m_pDrawer(NULL)
        {
        }

        bool SetState(u32 state, NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x003299CC
        // a step of the event (true: it is over)
        bool Update(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A680

        // the states
        bool BeginPass(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x00329A20
        bool UpdatePass(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x00329C2C
        bool BeginReceive(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x00329BBC
        bool UpdateReceive(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x00329EB4
        bool BeginPutAway(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A088
        bool UpdatePutAway(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A11C
        bool BeginPassCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A1B4
        bool UpdatePassCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A340
        bool BeginReceiveCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A2E4
        bool UpdateReceiveCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event); // 0x0032A4A4

        // (inline)
        void SetItem(const SvFgName& item, u8 wrap);
        void PlayPass(AcNpc* giver);

        static StateFuncs s_States[STATE_NUM];

        SvFgName m_Item;               // 0x00
        SvFgName m_NextItem;           // 0x04 (NpcTalkRecept::Event::KIND_BUY)
        u8 m_Wrap;                     // 0x08 BsHandItem::Item::Wrap
        u8 m_NextWrap;                 // 0x09
        u32 m_UnknownC;                // 0x0C
        u16 m_State;                   // 0x10 State
        u16 m_Step;                    // 0x12 of the state
        u16 m_Count;                   // 0x14
        u16 m_Timer;                   // 0x16
        bool m_IsFish;                 // 0x18 held with both hands (other animations)
        bool m_IsItemDone;             // 0x19
        BsHandItem::Drawer* m_pDrawer; // 0x1C (NULL: the item is drawn)
    };

    static const s32 NAME_INDEX_NONE = -1;

    explicit NpcDemoDollTalkRecept(AcNpc* npc); // 0x0032A760
    NpcDemoDollTalkRecept(); // (placeholder for the derived classes that are not decompiled yet)
    // 0x0032A7FC (deleting dtor)
    // 0x00773CE4 (thunk)
    // 0x00773C80 (deleting thunk)
    virtual ~NpcDemoDollTalkRecept() {} // 0x0032A860 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x0032A7FC slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    virtual void GetTag5_7(script::IWord* word); // 0x0071C110 slot 0x30
    virtual void GetWord238(script::IWord* word); // 0x00329090 slot 0x34
    virtual void GetTag5_35(script::IWord* word, u32 index); // 0x0071C2BC slot 0x44
    virtual s32 GetValue88(u8 gender); // 0x003291E0 slot 0x88
    virtual u32 GetVoice(); // 0x00725AC0 slot 0x118 | virtual slot, introduced by NpcTalkRecept
    virtual bool GetName(script::WordFix<9>* name, u8* mode); // 0x007258EC slot 0x138 | virtual slot, introduced by NpcTalkRecept
    // the NPCs of the demo (after they are created)
    virtual void SetNpcs(NpcList* npcs); // 0x0032901C slot 0x140
    // (AcNpcDemoDollBase::vf_0x120 of the doll with the sequence)
    virtual void vf_0x144(); // 0x003299C8 slot 0x144 | virtual slot, introduced by NpcDemoDollTalkRecept
    // steps of the initialization and finalization of the doll (true: done), and of every frame
    virtual bool Initialize(); // 0x003299C0 slot 0x148
    virtual bool Finalize(); // 0x00329980 slot 0x14C
    virtual void Calc(); // 0x0032908C slot 0x150
    // the item of an event that begins
    virtual void SetupItem(const ItemEvent* event); // 0x00329988 slot 0x154
    // a step of Command::KIND_CUSTOM (script::IFlowRecept::Result)
    virtual s32 RunCustomCommand(const Command::Args* args); // 0x00329238 slot 0x158

    // a step of Command::KIND_LOOK
    s32 RunLookCommand(const Command::Args* args); // 0x00329024
    // a step of the commands in an event of the flow; script::IFlowRecept::Result
    s32 RunCommands(const CommandRange* range); // 0x00329240
    s32 RunCommands(const CommandRange* range, const Command** current); // 0x00329274

    static void* operator new(size_t size, sead::Heap* heap); // 0x0032A8D4
    static void operator delete(void* ptr); // 0x0032A890

    // (inline)
    AcNpc* GetNpc(u32 index) const { return m_pNpcs->first[index]; }
    void Look(const Command::Args* args);

    const Command* m_pCommand;   // 0x260 the command that runs
    NpcList* m_pNpcs;            // 0x264
    DollItemCtrl m_DollItemCtrl; // 0x268
    u16 m_WaitFrames;            // 0x288 (Command::KIND_WAIT)
    s32 m_NameIndex;             // 0x28C the name of a special character in STR_SPNpc_name (NAME_INDEX_NONE: by its model)
    u32 m_Voice;                 // 0x290 (0: the one of the character)
};
ASSERT_SIZE(NpcDemoDollTalkRecept::DollItemCtrl, 0x20);
ASSERT_SIZE(NpcDemoDollTalkRecept::Command, 0xC);
ASSERT_SIZE(NpcDemoDollTalkRecept, 0x294);
