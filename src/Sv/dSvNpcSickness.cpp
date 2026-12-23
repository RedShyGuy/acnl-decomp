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
#include "Bs/dBsMenuMgrExtern.h"
#include "Npc/dNpcVillager.h"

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
    SvNpc* npc = GetGardenData()->GetNpcData()->villagers.Func305AC0(villager);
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
            present = PickVillagerGift(1, NULL, 0);
            kind = 1;
        } else if (days[i] == 3) {
            present = PickVillagerGift(0, history, npc->npc.villagerId);
            kind = 0;
        } else {
            present = PickVillagerGift(2, NULL, 0);
            kind = 2;
        }
        SvMail mail;
        mail.Func30D044(npc->npc.villagerId, &history->unk_0x0, 5, present, -1);
        if (npc->Func30D88C(&mail, &history->unk_0x0, 1, 1, NULL)) {
            for (s32 j = 0; j < 3; j++) {
                if (IsSamePlayer(&medicineGivers[j], giver)) {
                    netgame::ClearPlayerId(&medicineGivers[j]);
                }
            }
        } else {
            SvPlayer* player = players->Find(giver);
            if (player != NULL && npc != NULL) {
                player->filledWithFF.Func30D960(5, npc->npc.villagerId, kind, 0);
            }
        }
        SvAddActivityOf(SV_ACTIVITY_VILLAGER_FAVOR, giver, 1);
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
        item = PickVillagerGift(1, history, 0);
    } else if (days == 3) {
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, villager));
        if (npc != NULL) {
            item = PickVillagerGift(0, history, npc->npc.villagerId);
        } else {
            item = PickVillagerGift(1, history, 0);
        }
    } else {
        item = PickVillagerGift(2, history, 0);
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
    SvNpcSickness* sickness = &SvVillagers::FromNpcs(npcs)->sickness;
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
    if (SvVillagers::FromNpcs(npcs)->Func305AC0(index) == NULL) {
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

// The Thumb part of the sick villager (SvNpcSickness, Sv/dSvNpcSickness.h; all names are ours): the queries, the day of
// the sickness and the day change.
#pragma thumb

namespace {
// the villagers of a town
const u32 VILLAGER_NUM = 10;

// (inline) the villager of the index (NULL: out of range)
inline SvNpc* GetVillagerAt(SvNpc* npcs, u32 index)
{
    return index < VILLAGER_NUM ? &npcs[index] : NULL;
}

// (inline) the record of the index at a villager (NULL: out of range)
inline SvNpcHomeHistory* GetHomeHistoryAt(SvNpc* npc, u32 index)
{
    return index < 0x10 ? &npc->home[index] : NULL;
}
} // namespace

// 0x003088F4
s32 FindVillagerIndex(const SvNpcRef* npc, const SvNpc* npcs, u32 num)
{
    if (!npc->Func302050()) {
        return -1;
    }
    for (u32 i = 0; i < num; i++, npcs++) {
        if (npc->villagerId == npcs->npc.villagerId && IsSameTownId(&npc->townData1, &npcs->npc.townData1) &&
            IsSameTownId(&npc->townData2, &npcs->npc.townData2)) {
            return i;
        }
    }
    return -1;
}

// 0x0030977C
s32 GetSickVillager(const SvNpc* npcs, bool isWellToo)
{
    const SvNpcSickness* sickness = &SvVillagers::FromNpcs(npcs)->sickness;
    if (sickness->GetState() == SvNpcSickness::STATE_SICK ||
        (isWellToo && sickness->GetState() == SvNpcSickness::STATE_WELL)) {
        return sickness->villager;
    }
    return -1;
}

// 0x00118E3C
bool IsSickVillager(SvNpc* npcs, const SvNpc* npc)
{
    u32 index = FindVillagerIndex(&npc->npc, npcs, VILLAGER_NUM);
    if (index >= VILLAGER_NUM) {
        return false;
    }
    const SvNpcSickness* sickness = &SvVillagers::FromNpcs(npcs)->sickness;
    return sickness->GetState() != SvNpcSickness::STATE_NONE && sickness->villager == static_cast<s32>(index);
}

// 0x00309AE4
bool IsVillagerBirthday(const SvNpc* npc, const nn::fnd::DateTimeParameters* date)
{
    if (!npc->npc.Func302050()) {
        return false;
    }
    nn::fnd::DateTimeParameters day;
    if (date != NULL) {
        day = *date;
    } else {
        day = *time::GetCurrentDate();
    }
    time::Func308EF0(&day);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    s32 month = entry != NULL ? entry->birthMonth >> 4 : 1;
    if (month != day.month) {
        return false;
    }
    s32 birthDay = entry != NULL ? entry->birthDay : 1;
    return birthDay == day.day;
}

// 0x0030A4BC
bool UpdateSicknessRecovery(SvNpc* npcs, const nn::fnd::DateTimeParameters* date)
{
    u32 index = GetSickVillager(npcs, true);
    if (index >= VILLAGER_NUM) {
        return false;
    }
    SvNpc* npc = &npcs[index];
    if (npc == NULL || !npc->Func2FE4C0()) {
        return false;
    }

    SvNpcSickness* sickness = &SvVillagers::FromNpcs(npcs)->sickness;
    if (sickness->GetState() == SvNpcSickness::STATE_WELL) {
        sickness->SendThanks();
        sickness->Reset(date);
        return false;
    }

    // a day less with the medicine of the day (or anyway after the medicine of three days); well again after the last day
    s32 left = sickness->daysLeft;
    if (sickness->isWellAnyway) {
        left--;
    } else {
        const SvPlayerId* giver = sickness->GetMedicineGiver(left);
        if (giver != NULL && giver->IsValid()) {
            left--;
        }
    }
    if (left < 0) {
        sickness->state = SvNpcSickness::STATE_WELL;
        sickness->daysLeft = 3;
    } else {
        sickness->daysLeft = left;
        sickness->CountSickDay();
    }

    // the flag 26 of the records of all villagers is cleared
    SvNpc* villagers = GetGardenData()->GetNpcData()->villagers.npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* villager = GetVillagerAt(villagers, i);
        if (villager == NULL || !villager->Func2FE4C0()) {
            continue;
        }
        for (u32 j = 0; j < 0x10; j++) {
            SvNpcHomeHistory* history = GetHomeHistoryAt(villager, j);
            if (history != NULL) {
                history->flags.unk_0x6_4 = 0;
            }
        }
    }
    return true;
}

// 0x0010D450
void UpdateSicknessDay(SvNpc* npcs, s32 days)
{
    SvNpcSickness* sickness = &SvVillagers::FromNpcs(npcs)->sickness;
    if (days <= 0) {
        // the same day (or the clock was set back)
        if (static_cast<u32>(GetSickVillager(npcs, false)) >= VILLAGER_NUM) {
            return;
        }
        const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
        if (Func2FB6DC(time::SvTimeToParameters(&sickness->time), *now)) {
            sickness->Reset(now);
            return;
        }
        if (!sickness->medicineDate.IsValid()) {
            return;
        }
        if (Func2FB6DC(event::Func30A478(&sickness->medicineDate), *now)) {
            UpdateSicknessRecovery(npcs, now);
        }
        return;
    }

    // (the bug: with nobody sick, FindBirthdayVillager(-1) finds an empty place of the birthday list and the record is
    // reset, see SvNpcSickness; the version before Welcome amiibo tests IsVillagerBirthday(&npcs[sick], NULL) only for a
    // valid index, so the bug came with the birthday list)
    if (event::IsActive(event::EVENT_ID_TOY_DAY) || event::IsActive(event::EVENT_ID_HALLOWEEN) ||
        event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY) || event::IsActive(event::EVENT_ID_FESTIVALE) ||
        event::IsActive(event::EVENT_ID_HARVEST_FESTIVAL) ||
        FindBirthdayVillager(GetSickVillager(npcs, false)) >= 0) {
        sickness->Reset(time::GetCurrentDate());
        return;
    }

    // a day of the sickness for each day since the last play
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func30A5AC(&date, -(days - 1), 0, 0, 0);
    while (UpdateSicknessRecovery(npcs, &date)) {
        days--;
        time::Func30A5AC(&date, 1, 0, 0, 0);
        if (days == 0) {
            break;
        }
    }
}

#pragma arm
