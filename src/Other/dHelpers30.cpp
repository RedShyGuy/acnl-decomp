#include "decomp.h"
#include "Other/dHelpers30.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Other/dRegion.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "event/dEventBase.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "script/dScriptExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dCatalogList.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "field/field_Extern.h"
#include "hha/dHha.h"
#include "netgame/dGameFunctions.h"
#include "sead/seadCheckedArray.h"
#include "sead/seadIDelegate1.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvMuseum.h"
#include "script/dMailPhrase.h"
#include "Npc/dNpcVillager.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dHelpers31.h"
#include "Sound/sound_Extern.h"
#include "event/dEventBase.h"
#include "field/dStrcMap.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvStrc.h"
#include "script/dWordFix.h"
#include "Sv/dSvNpcSickness.h"
#include "nn/cfg/CTR/cfg_Types.h"
#include <stddef.h>

// (set from nn::cfg::CTR::GetRegion at the start, 0x0011DA38; CFG_REGION_MAX until then)
// 0x0095823C (name is ours)
u8 g_ConsoleRegion = nn::cfg::CTR::CFG_REGION_MAX;

// (the console regions 0 and 1 are their own index, 2 Europe, 5 Korea; all others 0)
// 0x003012B8 (name is ours)
u32 GetRegionIndex()
{
    const u8 region = g_ConsoleRegion;
    if (region == 0 || region == 1 || region == 2) {
        return region;
    }
    if (region == 5) {
        return REGION_INDEX_KOREA;
    }
    return REGION_INDEX_JAPAN;
}

// the ARM copies of the members of SmallBitArray (Other/dSmallBitArray.h)
// 0x00301504 (name is ours)
template void SmallBitArray<28>::Set(s32 index, bool isSet);
// 0x00301B84 (name is ours)
template void SmallBitArray<18>::Set(s32 index, bool isSet);
// 0x00814E7C (name is ours)
template void SmallBitArray<10>::SetAll(bool isSet);
// 0x00814E98 (name is ours)
template void SmallBitArray<10>::On(s32 index);
// 0x00814EC0 (name is ours)
template void SmallBitArray<10>::Off(s32 index);
// 0x00814EE8 (name is ours)
template void SmallBitArray<18>::SetAll(bool isSet);
// 0x00814F08 (name is ours)
template SmallBitArray<18>::SmallBitArray(bool isSet);
// 0x00814F38 (name is ours)
template void SmallBitArray<23>::SetAll(bool isSet);
// 0x00814F58 (name is ours)
template void SmallBitArray<23>::Set(s32 index, bool isSet);
// 0x00814FB0 (name is ours)
template SmallBitArray<23>::SmallBitArray(bool isSet);
// 0x00814FE0 (name is ours)
template void SmallBitArray<28>::SetAll(bool isSet);
// 0x00814FF8 (name is ours)
template SmallBitArray<28>::SmallBitArray(bool isSet);
// 0x0082A608 (name is ours)
template bool SmallBitArray<18>::Get(s32 index) const;
// 0x0082A630 (name is ours)
template bool SmallBitArray<23>::Get(s32 index) const;
// 0x0082A658 (name is ours)
template bool SmallBitArray<28>::Get(s32 index) const;

// (the local array of 18 month days of 0x104B54; out-of-line copy of the operator)
// 0x00301B64
template SvMonthDay& sead::CheckedArray<SvMonthDay, 18>::operator[](s32 idx);

namespace event {
// (the index of the first player of the town that is set and has playerSetNameAndTownName; 4: none)
// 0x00302218
u32 Func302218(void* object)
{
    SvPlayerData* players = static_cast<SvPlayerData*>(object);
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = &players->players[i];
        if (player->playerInfo.IsValid() && player->playerFlags.playerSetNameAndTownName) {
            return static_cast<u8>(i);
        }
    }
    return 4;
}
} // namespace event

// (the room of a player house: rooms[room] for a room below 6, else the first room)
// 0x0030521C
void* Func30521C(void* rooms, u32 room)
{
    SvPlayerHouse* house = static_cast<SvPlayerHouse*>(rooms);
    if (room >= 6) {
        return &house->rooms[0];
    }
    return &house->rooms[room];
}

// (the room is built: its size is not 1)
// 0x00305240
bool Func305240(void* entry)
{
    return static_cast<const SvRoom*>(entry)->flags.roomSize != 1;
}

// ---- list B2 (0x305000..0x30AFFF) ----

// 0x003055A4
s32 Func3055A4(s32 value)
{
    return value % 10;
}

// 0x0030884C (name is ours)
char16 (&GetNpcHomeHistoryUnk50(SvNpcHomeHistory* entry))[9]
{
    return entry->unk_0x50;
}

namespace event {
// 0x00308E74
u8 Func308E74()
{
    // (two tests of the dream town; the original calls GetNetgameType twice)
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM || netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return EVENT_ID_NONE;
    }
    for (EventBase* event = s_pActiveEvents; event != NULL; event = event->m_pNext) {
        if ((event->m_Info.kind & 3) == 0) {
            const u8 id = event->m_Info.id;
            if (id == EVENT_ID_MOTHERS_DAY || id == EVENT_ID_FATHERS_DAY || id == EVENT_ID_VALENTINES_DAY ||
                id == EVENT_ID_HALLOWEEN_PREPARATION) {
                return EVENT_ID_NONE;
            }
            return id;
        }
    }
    return EVENT_ID_NONE;
}
} // namespace event

// 0x00309378 (name is ours)
bool Func309378()
{
    const s32 hour = time::GetCurrentDate()->hour;
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        return static_cast<u32>(hour - 6) < 17;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
        return static_cast<u32>(hour - 2) >= 7;
    }
    return static_cast<u32>(hour - 9) < 14;
}

// 0x0030929C (name is ours)
bool Func30929C()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && !player->playerFlags.finishedFirstDay) {
        return false;
    }
    return Func309378();
}

// (the birthday villager of the first of the bits 9 and 10 of the record that is set; -1: none)
// 0x00309A70
s32 Func309A70(void* extra)
{
    const u8* bits = static_cast<const u8*>(extra);
    for (u32 i = 0; i < 2; i++) {
        const u32 bit = static_cast<u8>(i + 9);
        if (bit < 29 && ((bits[bit >> 3] >> (bit & 7)) & 1) != 0) {
            return GetBirthdayVillager(i);
        }
    }
    return -1;
}

// 0x00309C6C
bool Func309C6C(u8 id, const nn::fnd::DateTimeParameters* date)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    if (event::Func750EFC(date)) {
        const event::EventBase::Function function = event::s_EventFunctions[event::EventBase::FUNCTION_IS_ALL_DAY];
        for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
            if (event->m_Info.id == id) {
                return (event->*function)(NULL);
            }
        }
        return false;
    }
    nn::fnd::DateTimeParameters copy = *date;
    const event::EventBase::Function function = event::s_EventFunctions[event::EventBase::FUNCTION_IS_IN_TIME];
    for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
        if (event->m_Info.id == id) {
            return (event->*function)(&copy);
        }
    }
    return false;
}

// the sleeping hours of the personalities (hour << 8 | minute; Func309B70): the start and the end, the end with the
// early bird ordinance, the start with the night owl ordinance
// 0x0088FE30
extern const SleepHours s_SleepHours[8] = {
    {0x1700, 0x0900}, {0x0000, 0x0700}, {0x0400, 0x0A00}, {0x0200, 0x081E},
    {0x0000, 0x0600}, {0x0100, 0x0900}, {0x0200, 0x091E}, {0x0300, 0x0B00},
};
// 0x0088FE70
extern const u32 s_SleepEndsEarlyBird[8] = {0x071E, 0x0600, 0x0800, 0x0700, 0x0500, 0x0700, 0x0800, 0x081E};
// 0x0088FE90
extern const u32 s_SleepStartsNightOwl[8] = {0x011E, 0x021E, 0x0600, 0x031E, 0x0200, 0x0300, 0x0400, 0x051E};

// 0x003094C0
bool Func3094C0(void* data, const nn::fnd::DateTimeParameters* date)
{
    const u8* bits = static_cast<const u8*>(data);
    for (s32 i = 0; i < 14; i++) {
        const u8 hour = date->hour;
        const s32 minute = date->minute;
        const u8 kind = i;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            continue;
        }
        const SvPlayerFlags& flags = player->playerFlags;
        u32 bit;
        switch (hour) {
        case 6:
            if (minute > 55) {
                continue;
            }
            if (kind == 0) {
                bit = 0;
            } else if (kind == 11) {
                bit = 1;
            } else {
                continue;
            }
            break;
        case 9:
            if (minute > 30) {
                continue;
            }
            // fall through
        case 8:
            if (kind == 6 && flags.unk_0x12_6) {
                bit = 2;
            } else if (kind == 8 && flags.unk_0x15_1) {
                bit = 3;
            } else {
                continue;
            }
            break;
        case 13:
            if (minute > 30) {
                continue;
            }
            // fall through
        case 12:
            if (kind == 3 && flags.unk_0x6_1 != 0) {
                bit = 4;
            } else if (kind == 4 && flags.unk_0x6_1 > 4 && flags.unk_0x16_0) {
                bit = 5;
            } else {
                continue;
            }
            break;
        case 14:
            if (minute < 30) {
                continue;
            }
            // fall through
        case 15:
            if (kind == 5 && flags.knowKappn) {
                bit = 6;
            } else if (kind == 12 && flags.unk_0x7_0) {
                bit = 7;
            } else {
                continue;
            }
            break;
        case 17:
            if (minute < 30) {
                continue;
            }
            // fall through
        case 18:
            if (kind == 7 && flags.unk_0xC_0 != 0) {
                bit = 8;
            } else {
                continue;
            }
            break;
        case 21:
            if (minute > 55) {
                continue;
            }
            if (kind == 1) {
                bit = 9;
            } else if (kind == 13 && flags.receivedHhsIntro) {
                bit = 10;
            } else {
                continue;
            }
            break;
        case 1:
            if (minute > 30) {
                continue;
            }
            // fall through
        case 0:
            if (kind == 2) {
                bit = 13;
            } else if (kind == 9 && flags.unk_0xB_2) {
                bit = 11;
            } else if (kind == 10 && flags.kickIntroduced) {
                bit = 12;
            } else {
                continue;
            }
            break;
        default:
            continue;
        }
        if (bit < 15 && ((bits[bit >> 3] >> (bit & 7)) & 1) != 0) {
            return true;
        }
    }
    return false;
}

// (the owner of this object is another file, 0x00614xxx; its static initializer 0x00797Exx clears unk_0x1)
// 0x0094E948
Unknown94E948 g_Unknown94E948 = {0, 0, -1};

// 0x0030A254 (name is ours)
void ResetUnknown94E948()
{
    g_Unknown94E948.unk_0x0 = 0;
    g_Unknown94E948.unk_0x4 = -1;
}
