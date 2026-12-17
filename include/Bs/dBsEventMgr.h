#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "script/dITalkRecept.h"

// The announcements of the events (class name after the RTTI, the rest is ours): after the first day of the player it
// follows the phases of the current event (event::GetCurrentPhase) every 30 frames and shows the announcement of
// SYS_Announce with the number of the schedule of the event (demo order 11); during the countdown the countdown music is
// paused for it, at the full hour the camera tilts up.
// RTTI 10BsEventMgr @ 0x008CAF60
// vtable 0x008EBCE4 (vptr 0x008EBCEC), offset_to_top 0, 16 entries
class BsEventMgr : public ::Base
{
public:
    // the talk of the announcements
    // RTTI N10BsEventMgr6ReceptE @ 0x008CD808
    // vtable 0x008FA854 (vptr 0x008FA85C), offset_to_top 0, 63 entries
    class Recept : public ::script::ITalkRecept
    {
    public:
        // (inline in the constructor of BsEventMgr)
        Recept() {}
        virtual ~Recept(); // 0x00316D78 slot 0x00 (a nop that falls into ~ITalkRecept)
        // 0x0018FA0C slot 0x04 (deleting dtor)
        void GetVoices(sead::CheckedArray<u8, 4>* voices) override; // 0x0070B2C0 slot 0xF8
    };

    // the states (m_State; s_StateFuncs)
    enum State : u8
    {
        STATE_WAIT = 0,       // waits for the start of the event
        STATE_PHASE = 1,      // follows the phases of the event
        STATE_ANNOUNCE = 2,   // the announcement of a schedule
        STATE_WAIT_END = 3,   // waits for the end of the event
        STATE_COUNTDOWN = 4,  // the announcement of the countdown
        STATE_NUM = 5,
    };

    typedef void (BsEventMgr::*StateFunc)();

    BsEventMgr(); // 0x0018FB88
    virtual ~BsEventMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x0018FA1C slot 0x0C
    oml::framework::Result Finalize() override; // 0x0018FB20 slot 0x18
    oml::framework::Result Calc() override; // 0x0018FA84 slot 0x24

    void UpdatePhase(); // 0x0018F618
    void UpdateCountdown(); // 0x0018F6F4
    void UpdateAnnounce(); // 0x0018F884
    void UpdateWait(); // 0x0018F9BC
    // back to the start (event::Update calls it on event::g_pEventMgr)
    void Reset(); // 0x0018FA70
    void UpdateWaitEnd(); // 0x0018FB40

    static const StateFunc s_StateFuncs[STATE_NUM];

    s32 m_Timer;      // 0x14 the frames until the next check
    Recept m_Recept;  // 0x18
    u8 m_State;       // 0x94 State
    s32 m_Number;     // 0x98 the number of the message of SYS_Announce
    bool m_IsActive;  // 0x9C the player has finished the first day
};
ASSERT_OFFSET(BsEventMgr, m_Recept, 0x18);
ASSERT_OFFSET(BsEventMgr, m_State, 0x94);
ASSERT_SIZE(BsEventMgr, 0xA0);
