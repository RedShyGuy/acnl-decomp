#pragma once

#include "decomp.h"
#include "script/dIFlowRecept.h"
#include "script/dITalkRecept.h"
#include "sead/seadDelegateR.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadIDelegateR.h"

// five flags in a byte (no RTTI; name is ours): bits outside of 0..4 are ignored
struct BitFlag5
{
    static const u32 BIT_NUM = 5;

    BitFlag5() : m_Bits(0) {}

    bool Test(u32 bit) const { return bit < BIT_NUM && (((&m_Bits)[bit >> 3] >> (bit & 7)) & 1) != 0; }
    void Set(u32 bit, bool on); // 0x00814D20

    u8 m_Bits; // 0x0
};
ASSERT_SIZE(BitFlag5, 0x1);

// RTTI 22MoveFromTalkReceptBase @ 0x008CCDF8
// vtable 0x008F6A74 (vptr 0x008F6A7C), offset_to_top 0, 64 entries
// vtable 0x008F6B7C (vptr 0x008F6B84), offset_to_top -124, 14 entries
class MoveFromTalkReceptBase : public ::script::ITalkRecept, public ::script::IFlowRecept
{
public:
    MoveFromTalkReceptBase(); // 0x00330BC4
    virtual ~MoveFromTalkReceptBase() {} // 0x00330CC0 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x00330C94 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    // 0x00773D40 (thunk 124)
    // 0x00773D14 (deleting thunk 124)
    virtual void Slot94(); // 0x00330B38 slot 0x94
    virtual void OnMessageStart(script::TalkLabel* message); // 0x00330430 slot 0x9C
    virtual void OnEnd(); // 0x00330828 slot 0xAC
    virtual bool vf_0xFC(); // 0x00330AA8 slot 0xFC | virtual slot, introduced by MoveFromTalkReceptBase

    // the message of the file (the steps are in m_EventState); action is called until it returns true (names are ours)
    s32 RunMessageAction(s32 number, const char* file, sead::IDelegateR<bool>* action, bool isNext, bool b,
                         u8 waitIcon); // 0x0033043C
    bool UpdateMessage(); // 0x0033097C (the function of m_Delegate; name is ours)

    sead::IDelegateR<bool>* m_pCallback; // 0xF0
    sead::DelegateR<MoveFromTalkReceptBase, bool> m_Delegate; // 0xF4 UpdateMessage
    sead::FixedSafeString<32> m_MessageFile; // 0x104
    s32 m_MessageNumber;         // 0x130
    u8 m_State;                  // 0x134
    bool m_IsActionDone;         // 0x135
    u16 m_Timer;                 // 0x136
    u8 m_Unknown138;             // 0x138 (cleared at the start of a message)
    BitFlag5 m_Flags;            // 0x139
};
ASSERT_OFFSET(MoveFromTalkReceptBase, m_pCallback, 0xF0);
ASSERT_OFFSET(MoveFromTalkReceptBase, m_Unknown138, 0x138);
ASSERT_OFFSET(MoveFromTalkReceptBase, m_Flags, 0x139);
