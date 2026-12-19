// The Thumb part of the sick villager (SvNpcSickness, Sv/dSvNpcSickness.h; all names are ours): the queries, the day of the
// sickness and the day change (built with -mthumb -mfloat-abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Sv/dSvNpcSickness.h"

#include "Bs/dBsMenuMgrExtern.h"
#include "Npc/dNpcVillager.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

namespace {
// the villagers of a town
const u32 VILLAGER_NUM = 10;

// (inline) the villager of the index (NULL: out of range)
DECOMP_ALWAYS_INLINE SvNpc* GetVillagerAt(SvNpc* npcs, u32 index)
{
    return index < VILLAGER_NUM ? &npcs[index] : NULL;
}

// (inline) the record of the index at a villager (NULL: out of range)
DECOMP_ALWAYS_INLINE SvNpcHomeHistory* GetHomeHistoryAt(SvNpc* npc, u32 index)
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
