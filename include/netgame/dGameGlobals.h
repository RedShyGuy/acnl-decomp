#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Player/dBoatSeats.h"

namespace sead {
class Heap;
} // namespace sead

namespace netgame {
// Globals of the game that netgame reads; they are defined in dGameGlobals.cpp until their files are
// decompiled (all names are ours).

// the state of the tour desk of the island (Leilani, AcNpcSpTourDesk; defined in dAcNpcSpTourDesk.cpp with the
// functions below, all names are ours): what a player chose at the desk and, in a random match, which players asked
// for a talk with her (BsMenuTab) and whom she talks to next
struct TourStatus
{
    enum State
    {
        STATE_NONE = 0,
        STATE_TOUR = 1,   // a tour is chosen (tourName)
        STATE_RETURN = 2, // the return to the town is chosen
    };

    TourStatus()
        : state(STATE_NONE), tourName(-1), chooser(PLAYER_NO_INVALID), talker(PLAYER_NO_INVALID), talkRequests(0),
          returnChoice(0)
    {
    }

    // the choice ends (state, tour, chooser and returnChoice)
    void ClearChoice(); // 0x00283124
    // the bit of player in talkRequests (an inline function of the original; the Thumb code calls its copy)
    DECOMP_NOINLINE DECOMP_NOIPA bool IsTalkRequested(u32 player) const // 0x0071B5D8
    {
        return (talkRequests & (1 << player)) != 0;
    }

    u8 state;        // 0x0 State
    s8 tourName;     // 0x1 TourName (-1: none)
    u8 chooser;      // 0x2 the player who chose (PLAYER_NO_INVALID: none)
    u8 talker;       // 0x3 the player Leilani talks to next in a random match (PLAYER_NO_INVALID: none)
    u8 talkRequests; // 0x4 a bit per player who asked for a talk with her (random match)
    u8 returnChoice; // 0x5 the second answer was chosen for the return (Func32D4D0)
};
ASSERT_SIZE(TourStatus, 6);

extern TourStatus g_TourStatus;
// the player left the random match: Leilani talks to nobody, and the request of the player ends
void TourDeskOnPlayerLeft(PlayerNo player); // 0x00283100
// in a random match: the request of the own player for a talk is set / ends, and the tour desk of the host is told
void TourDeskRequestTalk(); // 0x00283260
void TourDeskCancelTalkRequest(); // 0x002831A0
// the request of player is set or cleared (a new number of a player in IslandMgr)
void TourDeskSetTalkRequest(u32 player, bool on); // 0x00283200
// the choice ends and Leilani talks to nobody
void TourDeskClearChoice(); // 0x00283234
// everything ends (also the requests)
void TourDeskReset(); // 0x00283328
// (a larger object of the game; only the seats are known, Func3043F4 resets it)
struct UnknownA83000
{
    BoatSeats boatSeats; // 0x0
};
extern void* g_pUnknown954238;
extern volatile u8 g_PlayerFlags;
extern UnknownA83000 g_UnknownA83000;
extern u8 g_EnteringPlayer;
} // namespace netgame
