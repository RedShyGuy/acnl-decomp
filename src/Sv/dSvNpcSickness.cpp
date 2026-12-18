// The sick villager (SvNpcSickness, Sv/dSvNpcSickness.h; all names are ours): the record, the roll and the thanks, and the
// list of the villagers whose birthday is today.

#include "Sv/dSvNpcSickness.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerActivity.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "math/dRandom.h"
#include "sead/seadCheckedArray.h"
#include "netgame/dGameFunctions.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

namespace {
// the places of the birthday list
const s32 BIRTHDAY_PLACE_NUM = 2;
// the empty place of the birthday list (the cause of the bug at SvNpcSickness: the index of "nobody sick" is -1 too)
const s32 BIRTHDAY_PLACE_EMPTY = -1;
} // namespace

// the villagers whose birthday is today (in the villager manager of the game at 0x00A83B90 +0x7E0; the object is not
// decompiled yet)
// 0x00A84370
sead::CheckedArray<s32, BIRTHDAY_PLACE_NUM> g_BirthdayVillagers;

// 0x0030C48C
void SvNpcSickness::Clear()
{
    time::SvTimeClear(&time);
    for (s32 i = 0; i < 3; i++) {
        netgame::ClearPlayerId(&medicineGivers[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        netgame::ClearPlayerId(&visitors[i]);
    }
    medicineDate.year = 0;
    medicineDate.month = 0;
    medicineDate.day = 0;
    villager = -1;
    isWellAnyway = 0;
    chance = -4;
    sickDays = 0;
    state = STATE_NONE;
    daysLeft = 3;
}

// 0x005BD5EC
SvNpcSickness::SvNpcSickness()
{
    Clear();
}

// 0x0030A3E4
void SvNpcSickness::Reset(const nn::fnd::DateTimeParameters* now)
{
    time::SvTimeSet(&time, *now);
    for (s32 i = 0; i < 3; i++) {
        netgame::ClearPlayerId(&medicineGivers[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        netgame::ClearPlayerId(&visitors[i]);
    }
    medicineDate.year = 0;
    medicineDate.month = 0;
    medicineDate.day = 0;
    villager = -1;
    isWellAnyway = 0;
    chance = 0;
    sickDays = 0;
    state = STATE_NONE;
    daysLeft = 3;
}

// 0x005BD354
void SvNpcSickness::SetMedicineDate()
{
    SvTime now;
    time::SvTimeSet(&now, *time::GetCurrentDate());
    time::SvTimeNormalize(&now);
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&now);
    event::Func30F6DC(&medicineDate, &date);
}

// 0x005BD3AC
void SvNpcSickness::AddMedicineGiver(const SvPlayerId* player)
{
    if (daysLeft < 3) {
        netgame::AssignPlayerId(&medicineGivers[daysLeft], player);
    }
}

// 0x005BD3D0
void SvNpcSickness::RemoveMedicineGiver(const SvPersonalId* player)
{
    for (s32 i = 0; i < 3; i++) {
        if (IsSamePlayer(&medicineGivers[i], &player->playerData)) {
            netgame::ClearPlayerId(&medicineGivers[i]);
        }
    }
}

// 0x005BD414
void SvNpcSickness::SetRewarded(const SvPersonalId* player)
{
    for (s32 i = 0; i < 3; i++) {
        if (IsSamePlayer(&medicineGivers[i], &player->playerData)) {
            state |= 1 << (i + 4);
        }
    }
}

// 0x005BD46C
void SvNpcSickness::RemoveVisitor(const SvPersonalId* player)
{
    for (s32 i = 0; i < 4; i++) {
        if (IsSamePlayer(&visitors[i], &player->playerData)) {
            for (; i < 3; i++) {
                netgame::AssignPlayerId(&visitors[i], &visitors[i + 1]);
            }
            netgame::ClearPlayerId(&visitors[3]);
            return;
        }
    }
}

// 0x0027A930
void SvNpcSickness::AddVisitor(const SvPersonalId* player)
{
    RemoveVisitor(player);
    for (s32 i = 3; i > 0; i--) {
        netgame::AssignPlayerId(&visitors[i], &visitors[i - 1]);
    }
    netgame::AssignPlayerId(&visitors[0], &player->playerData);
}

// 0x005BD4E8
void SvNpcSickness::Start(s32 index)
{
    for (s32 i = 0; i < 3; i++) {
        netgame::ClearPlayerId(&medicineGivers[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        netgame::ClearPlayerId(&visitors[i]);
    }
    medicineDate.year = 0;
    medicineDate.month = 0;
    medicineDate.day = 0;
    isWellAnyway = 0;
    time::SvTimeSet(&time, *time::GetCurrentDate());
    chance = 0;
    state = STATE_SICK;
    villager = index;
    daysLeft = 2;
}

// 0x005BD578
void SvNpcSickness::AddChance(s32 days, u32 month)
{
    s32 value = chance + days;
    if (value < -4) {
        value = -4;
    } else {
        const s32 max = (month == 3 || month == 6 || month == 9 || month == 11) ? 60 : 40;
        if (value > max) {
            value = max;
        }
    }
    chance = value;
}

// 0x005BD5C0
void SvNpcSickness::CountSickDay()
{
    sickDays++;
    if (sickDays >= 3) {
        isWellAnyway = 1;
        sickDays = 3;
    }
}

// 0x005BD00C
void SvNpcSickness::SendThanks()
{
    SvNpc* npc = Func305AC0(GetGardenData()->GetNpcData()->npcs, villager);
    if (npc == NULL) {
        return;
    }
    // the givers once each with their number of days (the count of a giver found again goes to the place of the day:
    // as in the original)
    SvPlayerId givers[3];
    s32 days[3];
    for (s32 i = 0; i < 3; i++) {
        netgame::ClearPlayerId(&givers[i]);
        days[i] = 0;
    }
    s32 num = 0;
    for (s32 i = 0; i < 3; i++) {
        const SvPlayerId* giver = &medicineGivers[i];
        if (!giver->IsValid() || IsRewarded(i)) {
            continue;
        }
        bool isNew = true;
        for (s32 j = 0; j < num; j++) {
            if (IsSamePlayer(&givers[j], giver)) {
                days[i]++;
                isNew = false;
            }
        }
        if (isNew) {
            netgame::AssignPlayerId(&givers[num], giver);
            days[num]++;
            num++;
        }
    }
    SvPlayerData* players = &GetGardenData()->players;
    for (s32 i = 0; i < num; i++) {
        SvPlayerId* giver = &givers[i];
        SvNpcHomeHistory* history = FindNpcHomeHistory(npc, giver);
        if (history == NULL) {
            continue;
        }
        SvFgName present;
        u32 kind;
        if (days[i] == 2) {
            present = Func5BB4D0(1, NULL, 0);
            kind = 1;
        } else if (days[i] == 3) {
            present = Func5BB4D0(0, history, npc->npc.villagerId);
            kind = 0;
        } else {
            present = Func5BB4D0(2, NULL, 0);
            kind = 2;
        }
        SvMail mail;
        Func30D044(&mail, npc->npc.villagerId, history, 5, present, -1);
        if (Func30D88C(npc, &mail, history, 1, 1, 0)) {
            for (s32 j = 0; j < 3; j++) {
                if (IsSamePlayer(&medicineGivers[j], giver)) {
                    netgame::ClearPlayerId(&medicineGivers[j]);
                }
            }
        } else {
            // (the giver is a player of the town: the record starts with its player id)
            SvPlayer* player = players->Find(reinterpret_cast<const SvPersonalId*>(giver));
            if (player != NULL && npc != NULL) {
                Func30D960(&player->filledWithFF, 5, npc->npc.villagerId, kind, 0);
            }
        }
        SvAddActivityOf(SV_ACTIVITY_VILLAGER_FAVOR, reinterpret_cast<const SvPersonalId*>(giver), 1);
    }
}

// 0x00757D4C (name is ours)
bool SvNpcSickness::IsUnrewardedGiver(const SvPersonalId* player) const
{
    for (s32 i = 0; i < 3; i++) {
        if (!IsRewarded(i) && IsSamePlayer(&medicineGivers[i], &player->playerData)) {
            return true;
        }
    }
    return false;
}

// 0x00757DB0 (name is ours)
const SvPlayerId* SvNpcSickness::GetMedicineGiver(u32 day) const
{
    if (day >= 3) {
        return NULL;
    }
    return &medicineGivers[day];
}

// 0x00757DD0 (name is ours)
const SvPlayerId* SvNpcSickness::PickOtherGiver(const SvPersonalId* player) const
{
    s32 num = 0;
    s32 picked = -1;
    for (s32 i = 0; i < 3; i++) {
        const SvPlayerId* giver = &medicineGivers[i];
        if (giver->IsValid() && !IsSamePlayer(giver, &player->playerData)) {
            num++;
            if (Func2FF638(num) == 0) {
                picked = i;
            }
        }
    }
    // (none: the place before the first one, as in the original)
    return &medicineGivers[picked];
}

// 0x00757E54 (name is ours)
bool SvNpcSickness::HasOtherGiver(const SvPersonalId* player) const
{
    for (s32 i = 0; i < 3; i++) {
        const SvPlayerId* giver = &medicineGivers[i];
        if (giver->IsValid() && !IsSamePlayer(giver, &player->playerData)) {
            return true;
        }
    }
    return false;
}

// 0x00757EB8 (name is ours)
bool SvNpcSickness::IsVisitor(const SvPersonalId* player) const
{
    for (s32 i = 0; i < 4; i++) {
        if (IsSamePlayer(&visitors[i], &player->playerData)) {
            return true;
        }
    }
    return false;
}

// 0x00757F08 (name is ours)
SvFgName SvNpcSickness::GetReward(const SvPersonalId* player, const SvNpcHomeHistory* history) const
{
    s32 days = 0;
    for (s32 i = 0; i < 3; i++) {
        if (IsSamePlayer(&medicineGivers[i], &player->playerData)) {
            days++;
        }
    }
    SvFgName item;
    if (days == 2) {
        item = Func5BB4D0(1, history, 0);
    } else if (days == 3) {
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.npcs, villager));
        if (npc != NULL) {
            item = Func5BB4D0(0, history, npc->npc.villagerId);
        } else {
            item = Func5BB4D0(1, history, 0);
        }
    } else {
        item = Func5BB4D0(2, history, 0);
    }
    return item;
}

// 0x005B7B30
void RollSickness(SvNpc* npcs, BitSet32* candidates, s32 days)
{
    if (event::IsActive(event::EVENT_ID_TOY_DAY) || event::IsActive(event::EVENT_ID_HALLOWEEN) ||
        event::IsActive(event::EVENT_ID_NPC_BIRTHDAY)) {
        return;
    }
    const SvShopZakka& store = GetGardenPlus()->data.townData.shops.shopZakka;
    if (store.nooklingState == 0) {
        return;
    }
    if (store.IsRenovationDay()) {
        return;
    }
    if (static_cast<u32>(GetSickVillager(npcs, true)) < 10) {
        return;
    }
    SvNpcSickness* sickness = &SvNpcData::FromNpcs(npcs)->sickness;
    if (time::SvTimeIsValid(&sickness->time)) {
        const nn::fnd::DateTimeParameters since = time::SvTimeToParameters(&sickness->time);
        const s32 passed = time::Func2FD4D8(time::GetCurrentDate(), &since, true);
        if (days > passed) {
            days = passed;
        }
    }
    const s32 last = sickness->villager;
    BitSet32 set;
    set = *candidates;
    if (last != -1) {
        set.Remove(last);
    }
    sickness->AddChance(days, time::GetCurrentDate()->month);
    if (static_cast<s32>(math::GetRandomF32(100.0f)) >= sickness->chance) {
        return;
    }
    const s32 index = set.PickRandom();
    if (Func305AC0(npcs, index) == NULL) {
        return;
    }
    sickness->Start(index);
    candidates->Remove(index);
}

// 0x0051E3C4
void ClearBirthdayVillagers()
{
    g_BirthdayVillagers[0] = BIRTHDAY_PLACE_EMPTY;
    g_BirthdayVillagers[1] = BIRTHDAY_PLACE_EMPTY;
}

// 0x0051E374
s32 AddBirthdayVillager(s32 villager)
{
    for (s32 i = 0; i < BIRTHDAY_PLACE_NUM; i++) {
        if (g_BirthdayVillagers[i] == BIRTHDAY_PLACE_EMPTY) {
            g_BirthdayVillagers[i] = villager;
            return i;
        }
    }
    return -1;
}

// 0x00309D64
s32 FindBirthdayVillager(s32 villager)
{
    if (g_BirthdayVillagers[0] == villager) {
        return 0;
    }
    if (g_BirthdayVillagers[1] == villager) {
        return 1;
    }
    return -1;
}
