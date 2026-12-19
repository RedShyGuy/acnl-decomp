#include "Sv/dSvDayChange.h"

#include "Other/dHelpers2F.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"
#include "Npc/dNpcVillager.h"
#include "event/event_Extern.h"

// The ARM part of the day change (names are ours).

// 0x00954AAC
s8 g_IsDayChangeWhilePlaying;
// 0x0095D230
s32 g_BulletinBoardPostCount = -1;
// (its own static initializer 0x00785418 sets the seed 100 with Random::Init; GCC builds it at compile time)
// 0x00785418 (static initializer)
// 0x00953BEC
math::Random g_DayRandom(100);

// 0x002FD6C8 (name is ours)
void SeedDayRandom(const nn::fnd::DateTimeParameters* date, u32 salt)
{
    // (a rough day number: the months and days are added, not counted in days)
    const s32 day = date->day + date->month + (date->year * 365 + 31);
    SeedDayRandomRaw(GetGardenPlus()->data.townData.checksum + day + salt +
                     GetGardenPlus()->data.townData.townData1.tid);
    const s32 skips = (salt & 7) + 3;
    for (s32 i = 0; i < skips; i++) {
        g_DayRandom.GetF32();
    }
}

// 0x0062DABC (name is ours)
void EndDayChangeWhilePlaying()
{
    g_IsDayChangeWhilePlaying = 0;
}

// 0x0062DAD0 (name is ours)
void BeginDayChangeWhilePlaying()
{
    g_IsDayChangeWhilePlaying = 1;
}

// 0x0062DAE4 (name is ours; no caller in code.bin)
// the personality (high four bits of VillagerEntry::kinds) of the villager is 0..3; also true without an entry
bool IsVillagerPersonalityLow(u32 villagerId)
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villagerId);
    if (entry == NULL) {
        return true;
    }
    switch (entry->kinds >> 4) {
    case 0:
    case 1:
        return true;
    case 2:
    case 3:
        return true;
    default:
        return false;
    }
}

// (meaning unknown; cleared by the day change when it runs after loading)
// 0x0094EDD3
u8 g_Unknown94EDD3;
// (the day change evaluates the town into it, Func2FAF88)
// 0x00A15B1C
TownEvaluation g_TownEvaluation;
