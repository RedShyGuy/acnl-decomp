#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "script/dITalkRecept.h"
#include "Sv/dSvCommon.h"
#include "field/dFieldTypes.h"

class Field;
namespace sead {
class Heap;
}

// The change of the day in the town (class name after the RTTI, the rest is ours; Thumb code, dBsGrowUpThumb.cpp): it waits
// for the time of the next day (one day after the saved time), then a demo (order 9) starts; after it the announcement of
// SYS_Player ("Hello, everyone! It's time to rise and shine!" in the morning, else "Let's see what this day holds") is shown,
// then the game is saved (stage Save) and the player goes to the town hall or the post office.
// RTTI 8BsGrowUp @ 0x008CD478
// vtable 0x008F9964 (vptr 0x008F996C), offset_to_top 0, 16 entries
class BsGrowUp : public ::Base
{
public:
    // the announcement (SYS_Player 051 / 052)
    // RTTI N8BsGrowUp6ReceptE @ 0x008D3FD0
    // vtable 0x0090BF68 (vptr 0x0090BF70), offset_to_top 0, 63 entries
    class Recept : public ::script::ITalkRecept
    {
    public:
        // (inline in the constructor of BsGrowUp)
        Recept() {}
        virtual ~Recept(); // 0x00117594 slot 0x00
        // 0x00117588 slot 0x04 (deleting dtor)
        void OnMessage(script::TalkLabel* message) override; // 0x0011753C slot 0x98
        void GetVoices(sead::CheckedArray<u8, 4>* voices) override; // 0x0011B526 slot 0xF8
    };

    // the states (m_State; the functions of s_UpdateFuncs / s_EnterFuncs)
    enum State : u8
    {
        STATE_WAIT = 0,   // waits for the next day
        STATE_DEMO = 1,   // waits until the demo is over (Func566B88 / Func566BC0)
        STATE_TALK = 2,   // the announcement
        STATE_SAVE = 3,   // the game is saved (stage Save)
        STATE_NUM = 4,
    };

    typedef void (BsGrowUp::*StateFunc)();

    BsGrowUp(); // 0x001177B8
    virtual ~BsGrowUp(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x0011759C slot 0x0C
    oml::framework::Result Finalize() override; // 0x00117674 slot 0x18
    oml::framework::Result Calc() override; // 0x001175D4 slot 0x24
    oml::framework::Result Draw() override; // 0x00117538 slot 0x30

    // the state machine (the enter function of the state, then the state)
    DECOMP_NOINLINE void SetState(u8 state); // 0x00316BF0
    void UpdateTalk(); // 0x00117344
    void EnterSave(); // 0x00117370
    void UpdateDemo(); // 0x00117388
    void EnterTalk(); // 0x001173A8
    void UpdateWait(); // 0x001173CC
    void EnterWait(); // 0x001174C8
    void UpdateNone(); // 0x001176DA
    // every frame: every ten minutes (x3) on the host, the field is updated (Func114E28) unless the player is on a stage or
    // a block where it must not
    void UpdateField(); // 0x001176DC
    // after the demo of the new day: the music of the change and the return to the town hall / post office
    static void TransitionAfterGrowUp(); // 0x0011768C

    // the field of the growth (libgarden: GetCurrentField = stage::GetField(s_CurrentField)); without one a field of its own
    static Field* GetCurrentField(); // 0x002FC9D8

    static s8 s_LastMinute;
    // (meaning unknown) when set, the day change evaluates the town again (Func103A18)
    static u8 s_Unknown953BAC;
    static FieldName s_CurrentField; // (name after libgarden)
    // (names are ours) the number of the town blocks with shells (UpdateFieldDay) and the heap of the growth objects
    static s32 s_ShellBlockNum;
    static sead::Heap* s_pHeap;
    static BsGrowUp* s_pInstance;
    static BsGrowUp* s_pReady;
    static StateFunc s_UpdateFuncs[STATE_NUM];
    static StateFunc s_EnterFuncs[STATE_NUM];

    SvTime m_NextDay __attribute__((packed)); // 0x13 the time of the next day (in the tail padding of Base)
    u8 _unk1B;
    Recept m_Recept;                          // 0x1C
    u8 m_State;                               // 0x98 State
    bool m_IsFieldUpdate;                     // 0x99 the field update is due
    bool m_IsLastDay;                         // 0x9A the next day is not after the date of the saved time (the end of
                                              // the calendar)
};
ASSERT_OFFSET(BsGrowUp, m_Recept, 0x1C);
ASSERT_OFFSET(BsGrowUp, m_State, 0x98);
ASSERT_SIZE(BsGrowUp, 0x9C);
