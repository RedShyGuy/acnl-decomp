#include "Sv/dSvPlayerActivity.h"

#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"

// The counters of the activity of a player in the week (the code 0x006F0900..0x006F10C8; all names are ours).

namespace {
// (inline in the original) a counter of one byte goes up, at most to 255
DECOMP_ALWAYS_INLINE void AddU8(u8* value, u32 count)
{
    u32 sum = *value + count;
    if (sum > 0xFF) {
        sum = 0xFF;
    }
    *value = sum;
}

// (inline in the original) a counter of three big-endian bytes goes up; from 0x1000000 on all bytes are 0xFF
DECOMP_ALWAYS_INLINE void AddU24(u8* value, u32 count)
{
    const u32 sum = count + ((value[0] << 16) + (value[1] << 8) + value[2]);
    if (count >= 0x1000000 || sum >= 0x1000000) {
        value[2] = 0xFF;
        value[1] = 0xFF;
        value[0] = 0xFF;
    } else {
        value[2] = sum;
        value[1] = sum >> 8;
        value[0] = sum >> 16;
    }
}

// (inline in the original) a counter of two big-endian bytes goes up; from 0x10000 on both bytes are 0xFF
DECOMP_ALWAYS_INLINE void AddU16(u8* value, u32 count)
{
    const u32 sum = count + ((value[0] << 8) + value[1]);
    if (sum >= 0x10000) {
        value[1] = 0xFF;
        value[0] = 0xFF;
    } else {
        value[1] = sum;
        value[0] = sum >> 8;
    }
}

DECOMP_ALWAYS_INLINE u32 GetU24(const u8* value)
{
    return (value[0] << 16) + (value[1] << 8) + value[2];
}

DECOMP_ALWAYS_INLINE u32 GetU16(const u8* value)
{
    return value[1] + (value[0] << 8);
}
} // namespace

// 0x006F0900 (name is ours)
u32 SvPlayerActivity::Evaluate() const
{
    if (Get(SV_ACTIVITY_UNKNOWN_14) >= 10) {
        return SV_ACTIVITY_RESULT_MANY_UNKNOWN_14;
    }
    const u32 back = Get(SV_ACTIVITY_BACK_IN_OWN_TOWN);
    const u32 unknown8 = Get(SV_ACTIVITY_UNKNOWN_8);
    if (back >= 15 && unknown8 >= 10) {
        return SV_ACTIVITY_RESULT_MANY_BACK_AND_UNKNOWN_8;
    }
    if (back >= 20) {
        return SV_ACTIVITY_RESULT_MOST_BACK_IN_OWN_TOWN;
    }
    if (unknown8 >= 20) {
        return SV_ACTIVITY_RESULT_MOST_UNKNOWN_8;
    }
    if (Get(SV_ACTIVITY_TREE_CUT) >= 20) {
        return SV_ACTIVITY_RESULT_MANY_TREES_CUT;
    }
    const u32 talks = Get(SV_ACTIVITY_VILLAGER_TALK);
    if (talks >= 150) {
        return SV_ACTIVITY_RESULT_MOST_VILLAGER_TALKS;
    }
    if (Get(SV_ACTIVITY_DESIGN_SAVED) >= 10) {
        return SV_ACTIVITY_RESULT_MANY_DESIGNS_SAVED;
    }
    const u32 fish = Get(SV_ACTIVITY_FISH_CAUGHT);
    const u32 insects = Get(SV_ACTIVITY_INSECT_CAUGHT);
    if (fish >= 70 && insects >= 70) {
        return SV_ACTIVITY_RESULT_MANY_FISH_AND_INSECTS;
    }
    const u32 seaCreatures = Get(SV_ACTIVITY_SEA_CREATURE_CAUGHT);
    if (seaCreatures >= 50) {
        return SV_ACTIVITY_RESULT_MOST_SEA_CREATURES;
    }
    if (fish >= 100) {
        return SV_ACTIVITY_RESULT_MOST_FISH;
    }
    if (insects >= 100) {
        return SV_ACTIVITY_RESULT_MOST_INSECTS;
    }
    const u32 bellsSpent = Get(SV_ACTIVITY_BELLS_SPENT);
    const u32 donation = Get(SV_ACTIVITY_DONATION);
    if (bellsSpent >= 50000 && donation >= 200000) {
        return SV_ACTIVITY_RESULT_MANY_BELLS_SPENT_AND_DONATION;
    }
    if (bellsSpent >= 100000) {
        return SV_ACTIVITY_RESULT_MOST_BELLS_SPENT;
    }
    if (donation >= 300000) {
        return SV_ACTIVITY_RESULT_MOST_DONATION;
    }
    if (Get(SV_ACTIVITY_OUTFIT_CHANGED) >= 50) {
        return SV_ACTIVITY_RESULT_MANY_OUTFIT_CHANGES;
    }
    const u32 flowers = Get(SV_ACTIVITY_FLOWER_PLANTED);
    const u32 saplings = Get(SV_ACTIVITY_SAPLING_PLANTED);
    if (flowers >= 10 && saplings >= 15) {
        return SV_ACTIVITY_RESULT_MANY_PLANTED;
    }
    const u32 watered = Get(SV_ACTIVITY_FLOWER_WATERED);
    const u32 weeds = Get(SV_ACTIVITY_WEED_PULLED);
    if (watered >= 30 && weeds >= 10) {
        return SV_ACTIVITY_RESULT_MANY_WATERED_AND_WEEDS;
    }
    if (watered >= 50) {
        return SV_ACTIVITY_RESULT_MOST_WATERED;
    }
    if (fish >= 70) {
        return SV_ACTIVITY_RESULT_MANY_FISH;
    }
    if (insects >= 70) {
        return SV_ACTIVITY_RESULT_MANY_INSECTS;
    }
    if (seaCreatures >= 30) {
        return SV_ACTIVITY_RESULT_MANY_SEA_CREATURES;
    }
    if (bellsSpent <= 5000) {
        return SV_ACTIVITY_RESULT_FEW_BELLS_SPENT;
    }
    if (talks >= 100) {
        return SV_ACTIVITY_RESULT_MANY_VILLAGER_TALKS;
    }
    if (Get(SV_ACTIVITY_VILLAGER_FAVOR) >= 15) {
        return SV_ACTIVITY_RESULT_MANY_VILLAGER_FAVORS;
    }
    if (Get(SV_ACTIVITY_PLAY_MINUTES) >= 900) {
        return SV_ACTIVITY_RESULT_MANY_PLAY_MINUTES;
    }
    if (back == 0 && unknown8 == 0) {
        return SV_ACTIVITY_RESULT_NO_BACK_AND_UNKNOWN_8;
    }
    return SV_ACTIVITY_RESULT_NONE;
}

// 0x006F0B74 (name is ours)
void SvPlayerActivity::SetNew()
{
    result = SV_ACTIVITY_RESULT_NEW;
}

// 0x006F0B80 (name is ours)
void SvPlayerActivity::ClearCounts()
{
    days = 0;
    fishCaught = 0;
    insectsCaught = 0;
    seaCreaturesCaught = 0;
    flowersPlanted = 0;
    saplingsPlanted = 0;
    treesCut = 0;
    bellsSpent[0] = 0;
    bellsSpent[1] = 0;
    bellsSpent[2] = 0;
    donation[0] = 0;
    donation[1] = 0;
    donation[2] = 0;
    unknown8 = 0;
    flowersWatered = 0;
    weedsPulled = 0;
    villagerTalks = 0;
    backInOwnTown = 0;
    outfitChanges = 0;
    unknown14 = 0;
    villagerFavors = 0;
    playMinutes[0] = 0;
    playMinutes[1] = 0;
    designsSaved = 0;
}

// 0x006F0BA8 (name is ours)
void SvPlayerActivity::AddDays(s32 days)
{
    if (days == 0) {
        return;
    }
    if (days < 0) {
        days = 1;
    }
    if (days >= 14) {
        result = SV_ACTIVITY_RESULT_AWAY;
        ClearCounts();
        return;
    }
    this->days += days;
    if (this->days >= 7) {
        result = Evaluate();
        ClearCounts();
    }
}

// 0x006F0C3C (name is ours)
void SvAddActivityOf(u32 counter, const SvPlayerId* id, u32 count)
{
    SvPlayer* player = GetGardenData()->players.Find(id);
    if (player != NULL) {
        player->activity.Add(counter, count);
    }
}

// 0x006F0C80 (name is ours)
void SvAddActivity(u32 counter, u32 count)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        player->activity.Add(counter, count);
    }
}

// 0x006F0CB4 (name is ours)
void SvPlayerActivity::Add(u32 counter, u32 count)
{
    switch (counter) {
    case SV_ACTIVITY_FISH_CAUGHT:
        AddU8(&fishCaught, count);
        break;
    case SV_ACTIVITY_INSECT_CAUGHT:
        AddU8(&insectsCaught, count);
        break;
    case SV_ACTIVITY_SEA_CREATURE_CAUGHT:
        AddU8(&seaCreaturesCaught, count);
        break;
    case SV_ACTIVITY_FLOWER_PLANTED:
        AddU8(&flowersPlanted, count);
        break;
    case SV_ACTIVITY_SAPLING_PLANTED:
        AddU8(&saplingsPlanted, count);
        break;
    case SV_ACTIVITY_TREE_CUT:
        AddU8(&treesCut, count);
        break;
    case SV_ACTIVITY_BELLS_SPENT:
        AddU24(bellsSpent, count);
        break;
    case SV_ACTIVITY_DONATION:
        AddU24(donation, count);
        break;
    case SV_ACTIVITY_UNKNOWN_8:
        AddU8(&unknown8, count);
        break;
    case SV_ACTIVITY_FLOWER_WATERED:
        AddU8(&flowersWatered, count);
        break;
    case SV_ACTIVITY_WEED_PULLED:
        AddU8(&weedsPulled, count);
        break;
    case SV_ACTIVITY_VILLAGER_TALK:
        AddU8(&villagerTalks, count);
        break;
    case SV_ACTIVITY_BACK_IN_OWN_TOWN:
        AddU8(&backInOwnTown, count);
        break;
    case SV_ACTIVITY_OUTFIT_CHANGED:
        AddU8(&outfitChanges, count);
        break;
    case SV_ACTIVITY_UNKNOWN_14:
        AddU8(&unknown14, count);
        break;
    case SV_ACTIVITY_VILLAGER_FAVOR:
        AddU8(&villagerFavors, count);
        break;
    case SV_ACTIVITY_PLAY_MINUTES:
        AddU16(playMinutes, count);
        break;
    case SV_ACTIVITY_DESIGN_SAVED:
        AddU8(&designsSaved, count);
        break;
    }
}

// 0x006F0FA0 (name is ours)
u32 SvPlayerActivity::Get(u32 counter) const
{
    switch (counter) {
    case SV_ACTIVITY_FISH_CAUGHT:
        return fishCaught;
    case SV_ACTIVITY_INSECT_CAUGHT:
        return insectsCaught;
    case SV_ACTIVITY_SEA_CREATURE_CAUGHT:
        return seaCreaturesCaught;
    case SV_ACTIVITY_FLOWER_PLANTED:
        return flowersPlanted;
    case SV_ACTIVITY_SAPLING_PLANTED:
        return saplingsPlanted;
    case SV_ACTIVITY_TREE_CUT:
        return treesCut;
    case SV_ACTIVITY_BELLS_SPENT:
        return GetU24(bellsSpent);
    case SV_ACTIVITY_DONATION:
        return GetU24(donation);
    case SV_ACTIVITY_UNKNOWN_8:
        return unknown8;
    case SV_ACTIVITY_FLOWER_WATERED:
        return flowersWatered;
    case SV_ACTIVITY_WEED_PULLED:
        return weedsPulled;
    case SV_ACTIVITY_VILLAGER_TALK:
        return villagerTalks;
    case SV_ACTIVITY_BACK_IN_OWN_TOWN:
        return backInOwnTown;
    case SV_ACTIVITY_OUTFIT_CHANGED:
        return outfitChanges;
    case SV_ACTIVITY_UNKNOWN_14:
        return unknown14;
    case SV_ACTIVITY_VILLAGER_FAVOR:
        return villagerFavors;
    case SV_ACTIVITY_PLAY_MINUTES:
        return GetU16(playMinutes);
    case SV_ACTIVITY_DESIGN_SAVED:
        return designsSaved;
    }
    return 0;
}

// 0x007713E4 (name is ours)
u32 SvPlayerActivity::GetResult(bool isNewHidden) const
{
    if (result == SV_ACTIVITY_RESULT_NEW && isNewHidden) {
        return 0;
    }
    return result;
}
