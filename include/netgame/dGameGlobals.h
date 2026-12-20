#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Player/dBoatSeats.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"

class SvFgName;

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
// the music of a room with a stereo (AcFtrAudio; names are ours): the song that plays since startTime, the next one
// and the playlist of the songs of the owner (songs: indices of the KIND_MUSIC items, -1: none)
struct RoomMusic
{
    static const u32 PLAYLIST_NUM = 8;

    // no song, empty playlists
    RoomMusic(); // 0x004EA5B8
    // the song starts at time (not a song: -1)
    void SetSong(u64 time, const SvFgName* song); // 0x004EA588
    // (inline copies of the original)
    // the playlist / the next playlist has no song
    DECOMP_NOINLINE bool IsPlaylistEmpty() const; // 0x00746548
    DECOMP_NOINLINE bool IsNextPlaylistEmpty() const; // 0x00746580
    // the index of song in the playlist (-1: the song of the record; result -1: none)
    DECOMP_NOINLINE s32 FindSong(s32 song) const; // 0x007465B8
    // a song of the playlist (isPlaylist) or of the next playlist (-1: none)
    DECOMP_NOINLINE s32 GetSong(u32 index, bool isPlaylist) const; // 0x00746600

    u64 startTime __attribute__((packed, aligned(4))); // 0x00 the session time the song started at
    s8 song;                      // 0x08
    s8 nextSong;                  // 0x09
    s8 playlist[PLAYLIST_NUM];        // 0x0A
    s8 nextPlaylist[PLAYLIST_NUM];    // 0x12
    u8 _1A[6];
};
ASSERT_SIZE(RoomMusic, 0x20);
// the music of the room of a stage (the rooms of the player houses, the museum showrooms, the NPC houses and the
// two campers; NULL: none; 0x00203B10 is the nop entry of 0x00203B14)
RoomMusic* GetRoomMusic(stage::Name stage); // 0x00203B10

// (a larger object of the game; Func3043F4 resets it)
struct UnknownA83000
{
    static const u32 ROOM_MUSIC_NUM = 40;

    BoatSeats boatSeats;                       // 0x000
    u8 _4[0x2E4];
    RoomMusic roomMusic[ROOM_MUSIC_NUM];       // 0x2E8 24 player house rooms, 4 showrooms, 10 NPC houses, 2 campers
};
ASSERT_OFFSET(UnknownA83000, roomMusic, 0x2E8);
ASSERT_SIZE(UnknownA83000, 0x7E8);
// (an object of the game, game code at 0x1AD1C0..; names are ours)
struct Unknown954238
{
    // four items (Func1AD28C copies them from the town); the host sends them with the random match and island data
    struct Items
    {
        // (a copy in the collection area; name is ours) the item of the shop of the tour desk at the sales place index
        // (index >= 4: the empty item); the place 3 shows NAME_CLUB_TORTIMER_FORM_SPRITE when there is no random match
        // and only one player
        DECOMP_NOINLINE SvFgName GetIslandShopItem(u32 index) const; // 0x00713910

        u32 words[4]; // SvFgName (the words are copied as a whole)
    };

    u8 unk_0x0[0x10];
    Items items; // 0x10
};
ASSERT_OFFSET(Unknown954238, items, 0x10);
ASSERT_SIZE(Unknown954238::Items, 0x10);
extern Unknown954238* g_pUnknown954238;
extern volatile u8 g_PlayerFlags;
extern UnknownA83000 g_UnknownA83000;
extern u8 g_EnteringPlayer;
} // namespace netgame
