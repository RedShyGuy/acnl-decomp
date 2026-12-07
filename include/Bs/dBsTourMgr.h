#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// The course of a tour of the island (class and SetState after libgarden, the other names are ours): a state that
// netgame::IslandMgr starts (2), that waits for the play (3, 4: the music speeds up in the last 30 seconds) and ends
// with the finish sound (5); the host then locks the next step (6).
// RTTI 9BsTourMgr @ 0x008CD760
// vtable 0x008FA530 (vptr 0x008FA538), offset_to_top 0, 16 entries
class BsTourMgr : public ::Base
{
public:
    class TourMgrHioNode;

    // (libgarden: an empty enum of u8; names ours where the code shows the meaning)
    enum State : u8
    {
        STATE_NONE = 0,
        STATE_UNKNOWN_1 = 1,
        STATE_START = 2,      // set by netgame::IslandMgr: the island year, the module of the hide-and-seek tour
        STATE_UNKNOWN_3 = 3,  // until g_Unknown951718 has mode 4
        STATE_PLAY = 4,       // the time of the tour runs
        STATE_FINISH = 5,     // SE_SYS_TOUR_GAME_FINISH
        STATE_UNKNOWN_6 = 6,  // the host has netgame::RequestLock4
    };

    BsTourMgr(); // 0x006E16B8
    virtual ~BsTourMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x006E153C slot 0x0C
    oml::framework::Result Finalize() override; // 0x006E1664 slot 0x18
    oml::framework::Result Calc() override; // 0x006E1558 slot 0x24
    oml::framework::Result Draw() override; // 0x006E1534 slot 0x30

    static u8 GetState(); // 0x006E13E0
    // Func114828, then no state
    static void Reset(); // 0x006E13F0
    DECOMP_NOINLINE static void SetState(State state); // 0x006E1404 | libgarden
    // the players on the tour (1 without a network game)
    static u8 GetPlayerNum(); // 0x006E1510
    static void SetStateUnknown1(); // 0x006E1550

    static u8 s_State;           // State
    static bool s_IsTimeWarned;  // the music sped up for the last 30 seconds
    static BsTourMgr* s_pInstance;
};
