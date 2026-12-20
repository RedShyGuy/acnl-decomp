#pragma once

#include "decomp.h"

struct SvPersonalId;
struct SvPlayerId;

// The activity of a player in the week: 18 counters (SvPlayer::activity) that the game counts while it is played;
// after seven days (AddDays) one result is picked from them and the counters start again. The result is read by
// Func7713C8 (a branch tag of the talks). All names are ours, after the code that counts.
enum SvActivityCounter {
    SV_ACTIVITY_FISH_CAUGHT = 0,       // AcPlayer::OnCatchFish
    SV_ACTIVITY_INSECT_CAUGHT = 1,     // AcPlayer::OnCatchInsect
    SV_ACTIVITY_SEA_CREATURE_CAUGHT = 2, // AcPlayer::OnCatchSeaCreature
    SV_ACTIVITY_FLOWER_PLANTED = 3,    // fgobj::PlaceAction::PlaceResult
    SV_ACTIVITY_SAPLING_PLANTED = 4,   // fgobj::PlaceAction::PlaceResult
    SV_ACTIVITY_TREE_CUT = 5,          // fgobj::PlaceAction::PlaceResult
    SV_ACTIVITY_BELLS_SPENT = 6,       // CountBellsSpent (the Bells spent in the shops; 24 bits)
    SV_ACTIVITY_DONATION = 7,          // AtmWindow (the Bells donated; 24 bits)
    SV_ACTIVITY_UNKNOWN_8 = 8,
    SV_ACTIVITY_FLOWER_WATERED = 9,    // fgobj (the flowers the own watering can reaches)
    SV_ACTIVITY_WEED_PULLED = 10,      // fgobj::PlaceAction::PlaceResult
    SV_ACTIVITY_VILLAGER_TALK = 11,    // AcNpcNml (a talk with a villager begins)
    SV_ACTIVITY_BACK_IN_OWN_TOWN = 12, // BsSvMgr::SaveStep::Step_BackInOwnTown
    SV_ACTIVITY_OUTFIT_CHANGED = 13,   // AcPlayer (CHANGE_OUTFIT)
    SV_ACTIVITY_UNKNOWN_14 = 14,
    SV_ACTIVITY_VILLAGER_FAVOR = 15,   // AcNpcNml::TalkRcpt (a favor for a villager is rewarded)
    SV_ACTIVITY_PLAY_MINUTES = 16,     // SvPlayer::AddPlaytime (the full minutes; 16 bits)
    SV_ACTIVITY_DESIGN_SAVED = 17,     // BsMenuEdit (a design is saved)
    SV_ACTIVITY_NUM = 18,
};

// The result of a week (SvPlayerActivity::result; Evaluate takes the first that applies, in this order). The names are
// ours, after the counters Evaluate tests (what the talks make of them is not known yet).
enum SvActivityResult {
    SV_ACTIVITY_RESULT_NEW = 1,                     // SetNew (a new player; no week counted yet)
    SV_ACTIVITY_RESULT_AWAY = 2,                    // AddDays: 14 days or more at once
    SV_ACTIVITY_RESULT_MANY_UNKNOWN_14 = 3,         // UNKNOWN_14 >= 10
    SV_ACTIVITY_RESULT_MANY_BACK_AND_UNKNOWN_8 = 4, // BACK_IN_OWN_TOWN >= 15 and UNKNOWN_8 >= 10
    SV_ACTIVITY_RESULT_MOST_BACK_IN_OWN_TOWN = 5,   // BACK_IN_OWN_TOWN >= 20
    SV_ACTIVITY_RESULT_MOST_UNKNOWN_8 = 6,          // UNKNOWN_8 >= 20
    SV_ACTIVITY_RESULT_MANY_TREES_CUT = 7,          // TREE_CUT >= 20
    SV_ACTIVITY_RESULT_MOST_VILLAGER_TALKS = 8,     // VILLAGER_TALK >= 150
    SV_ACTIVITY_RESULT_MANY_DESIGNS_SAVED = 9,      // DESIGN_SAVED >= 10
    SV_ACTIVITY_RESULT_MANY_FISH_AND_INSECTS = 10,  // FISH_CAUGHT >= 70 and INSECT_CAUGHT >= 70
    SV_ACTIVITY_RESULT_MOST_SEA_CREATURES = 11,     // SEA_CREATURE_CAUGHT >= 50
    SV_ACTIVITY_RESULT_MOST_FISH = 12,              // FISH_CAUGHT >= 100
    SV_ACTIVITY_RESULT_MOST_INSECTS = 13,           // INSECT_CAUGHT >= 100
    SV_ACTIVITY_RESULT_MANY_BELLS_SPENT_AND_DONATION = 14, // BELLS_SPENT >= 50000 and DONATION >= 200000
    SV_ACTIVITY_RESULT_MOST_BELLS_SPENT = 15,         // BELLS_SPENT >= 100000
    SV_ACTIVITY_RESULT_MOST_DONATION = 16,          // DONATION >= 300000
    SV_ACTIVITY_RESULT_MANY_OUTFIT_CHANGES = 17,    // OUTFIT_CHANGED >= 50
    SV_ACTIVITY_RESULT_MANY_PLANTED = 18,           // FLOWER_PLANTED >= 10 and SAPLING_PLANTED >= 15
    SV_ACTIVITY_RESULT_MANY_WATERED_AND_WEEDS = 19, // FLOWER_WATERED >= 30 and WEED_PULLED >= 10
    SV_ACTIVITY_RESULT_MOST_WATERED = 20,           // FLOWER_WATERED >= 50
    SV_ACTIVITY_RESULT_MANY_FISH = 21,              // FISH_CAUGHT >= 70
    SV_ACTIVITY_RESULT_MANY_INSECTS = 22,           // INSECT_CAUGHT >= 70
    SV_ACTIVITY_RESULT_MANY_SEA_CREATURES = 23,     // SEA_CREATURE_CAUGHT >= 30
    SV_ACTIVITY_RESULT_FEW_BELLS_SPENT = 24,          // BELLS_SPENT <= 5000
    SV_ACTIVITY_RESULT_MANY_VILLAGER_TALKS = 25,    // VILLAGER_TALK >= 100
    SV_ACTIVITY_RESULT_MANY_VILLAGER_FAVORS = 26,   // VILLAGER_FAVOR >= 15
    SV_ACTIVITY_RESULT_MANY_PLAY_MINUTES = 27,      // PLAY_MINUTES >= 900
    SV_ACTIVITY_RESULT_NO_BACK_AND_UNKNOWN_8 = 28,  // BACK_IN_OWN_TOWN and UNKNOWN_8 are both 0
    SV_ACTIVITY_RESULT_NONE = 49,                   // none of them
};

// the counters (each at most 255, BELLS_SPENT and DONATION 24 bits, PLAY_MINUTES 16 bits, big-endian bytes; names ours)
struct SvPlayerActivity {
    // a new player: the result is SV_ACTIVITY_RESULT_NEW
    void SetNew(); // 0x006F0B74
    // the days and the counters are cleared
    void ClearCounts(); // 0x006F0B80
    // days have passed (negative: one): from 14 days on the result is SV_ACTIVITY_RESULT_AWAY, after seven days the
    // counters are evaluated; both start the counting again
    void AddDays(s32 days); // 0x006F0BA8
    // the result of the counters of the week (SvActivityResult)
    DECOMP_NOINLINE u32 Evaluate() const; // 0x006F0900
    // a counter goes up (it stays at its largest value) / its value (0 for a counter from SV_ACTIVITY_NUM on)
    void Add(u32 counter, u32 count); // 0x006F0CB4
    DECOMP_NOINLINE u32 Get(u32 counter) const; // 0x006F0FA0
    // (copy in the collecting area; name is ours) the result, with 0 for SV_ACTIVITY_RESULT_NEW when isNewHidden is set
    u32 GetResult(bool isNewHidden) const; // 0x007713E4

    /* 0x0000 */ u32 result; // SvActivityResult
    /* 0x0004 */ u8 days;
    /* 0x0005 */ u8 fishCaught;
    /* 0x0006 */ u8 insectsCaught;
    /* 0x0007 */ u8 seaCreaturesCaught;
    /* 0x0008 */ u8 flowersPlanted;
    /* 0x0009 */ u8 saplingsPlanted;
    /* 0x000A */ u8 treesCut;
    /* 0x000B */ u8 bellsSpent[3];
    /* 0x000E */ u8 donation[3];
    /* 0x0011 */ u8 unknown8;
    /* 0x0012 */ u8 flowersWatered;
    /* 0x0013 */ u8 weedsPulled;
    /* 0x0014 */ u8 villagerTalks;
    /* 0x0015 */ u8 backInOwnTown;
    /* 0x0016 */ u8 outfitChanges;
    /* 0x0017 */ u8 unknown14;
    /* 0x0018 */ u8 villagerFavors;
    /* 0x0019 */ u8 playMinutes[2];
    /* 0x001B */ u8 designsSaved;
};
ASSERT_SIZE(SvPlayerActivity, 0x1C);

// a counter of the current player goes up (nothing without one; name is ours)
void SvAddActivity(u32 counter, u32 count); // 0x006F0C80
// a counter of the player of the town with the personal id goes up (nothing when there is none; name is ours)
void SvAddActivityOf(u32 counter, const SvPlayerId* id, u32 count); // 0x006F0C3C
