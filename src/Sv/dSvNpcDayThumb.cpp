#include "Sv/dSvNpcDay.h"

#include "Ac/dAcNpcNml.h"
#include "Bs/dBsWeatherRain.h"
#include "Npc/dNpcVillager.h"
#include "Sv/dSvFgNameSet.h"
#include "script/dScriptExtern.h"
#include "Sound/sound_Extern.h"
#include "Item/item_Api.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "field/dField.h"
#include "Other/dHelpers2F.h"
#include "stage/stage_Api.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "Other/dProcMgr.h"
#include "netgame/dSaveBlock.h"
#include "netgame/dNetGameMgr.h"
#include "script/dScriptExtern.h"
#include "Other/dAtmWindow.h"
#include "Other/dMailLoadAdapt.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcId.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRequests.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Sv/dSvPersonalId.h"
#include "weather/weather_Api.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerFlags.h"
#include "Sv/dSvTown.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// The Thumb part of the daily update of the villagers (names are ours).

// 0x0010CBD0 (name is ours)
void Func10CBD0(SvNpc* npcs, BitSet32* villagers, bool hasFreeUnit)
{
    if (!hasFreeUnit) {
        return;
    }
    if (villagers->count == 0) {
        return;
    }
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    if (data->unk_0x1764E.villager != -1) {
        return;
    }
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    time::Func308EF0(&today);
    SvNpcDataUnk1764E* record = &data->unk_0x1764E;
    nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&record->time);
    time::Func308EF0(&last);
    s32 passed = time::Func2FD4D8(&today, &last, true);
    if (passed < 0) {
        time::SvTimeSet(&record->time, today);
        passed = 0;
    }
    // the chance in percent grows with the days since the time of the record
    s32 chance;
    if (record->unk_0x9 == 2) {
        chance = (passed - 7) * 20;
    } else {
        chance = (passed - 2) * 5;
        if (chance > 50) {
            chance = 50;
        }
    }
    if (static_cast<s32>(Func2FF638(100)) >= chance) {
        return;
    }
    Func5BCAE0(record, villagers->PickRandom());
    villagers->Remove(data->unk_0x1764E.villager);
}

// 0x0010CCB8 (name is ours)
void UpdateVillagerDayStates(SvNpc* npcs)
{
    const nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    SvPlayer* player = Func3091F0(Func3091E4());
    // the kinds of the day: 0 at home, 1 Re-Tail, 2 the cafe, 3 and 4 other places (see below)
    BitSet32 kinds(5, 31);
    if (!Func51D0CC()) {
        kinds.Clear();
        kinds.Add(0);
    } else {
        bool isReTail = false;
        if (!netgame::IsMultiPlayer() && event::Func308E74() == event::EVENT_ID_NONE) {
            SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
            if (host != NULL && host->playerFlags.finishedFirstDay && host->playerFlags.unk_0x4_1 && Func30929C() &&
                Func309378() &&
                GetGardenPlus()->data.townData.shops.campground.campingCars[1] != NPC_ID_SP_FIRST + 2) {
                isReTail = true;
            }
        }
        if (!isReTail) {
            kinds.Remove(1);
        }
        bool isCafe = false;
        if (!netgame::IsMultiPlayer() && IsStructurePlaced(STRUCTURE_CAFE) &&
            event::Func308E74() == event::EVENT_ID_NONE) {
            SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
            if (host != NULL && host->playerFlags.finishedFirstDay &&
                !Func3094C0(&GetGardenPlus()->data.townData.unk_0x1DABC, time::GetCurrentDate())) {
                isCafe = true;
            }
        }
        if (!isCafe) {
            kinds.Remove(2);
        }
    }

    const s32 sick = GetSickVillager(npcs, false);
    s32 villagerB = -1;
    s32 villagerC = -1;
    s32 villagerA = -1;
    if (player != NULL) {
        SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
        if (Func3097A8(request)) {
            villagerC = request->unk_0xC;
            villagerB = request->villager;
        }
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    if (!Func3097CC(&data->unk_0x173CA)) {
        villagerA = data->unk_0x173CA.unk_0x16.villager;
    }
    const bool isAprilFools = event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY);

    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc)) {
            continue;
        }
        if (npc->unk_0x250E >= 2) {
            continue;
        }
        npc->unk_0x250F = 24;
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        NpcNmlRecord::Func309828(record, 14, false);
        u8 state;
        if (IsNpcNmlRecordUnk44Bit(record, 5) || i == villagerC || i == villagerA) {
            state = 0;
            goto set;
        }
        if (IsNpcNmlRecordUnk44Bit(record, 6)) {
            state = 3;
            goto set;
        }
        {
            SvNpc* self = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
            if (self != NULL && Func2FE4C0(self) && self != NULL && Func309A14(self)) {
                state = 2;
                goto set;
            }
            const s32 partner = Func309A70(record);
            SvNpc* other = static_cast<u32>(partner) < 10 ? &npcs[partner] : NULL;
            if (other != NULL && Func2FE4C0(other) && other != NULL && IsVillagerBirthday(other, NULL) &&
                Func309A14(other)) {
                state = 3;
                goto set;
            }
        }
        if (Func309B70(npc, &today)) {
            // (asleep)
            SvPlayer* current = netgame::IsMultiplePlayer() ? SvGetNetPlayer(netgame::PLAYER_NO_0)
                                                            : Func3091F0(Func3091E4());
            NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
            if (current != NULL) {
                if (!current->playerFlags.finishedFirstDay) {
                    state = 2;
                    goto set;
                }
                if (info->aprilFoolsVillager == i) {
                    state = 2;
                    goto set;
                }
                if (Func309C6C(event::EVENT_ID_TOY_DAY, time::GetCurrentDate()) &&
                    !(current->specialMail.unk_0x34 & (1 << i))) {
                    state = 2;
                    goto set;
                }
            }
            SvNpc* self = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
            if (self != NULL && Func2FE4C0(self) && self != NULL && !netgame::IsMultiPlayer()) {
                SvNpc* town = GetGardenPlus()->data.npcData.npcs;
                const s32 index = FindVillagerIndex(&self->npc, town, 10);
                NpcNmlRecord* own = Func2FE4A0(index);
                if (own != NULL && IsNpcNmlRecordUnk44Bit(own, 5)) {
                    state = 2;
                    goto set;
                }
                if (static_cast<s8>(SvNpcData::FromNpcs(town)->unk_0x19767[0]) != index &&
                    FindBirthdayVillager(index) >= 0 && Func309A14(self) && time::GetCurrentDate()->hour >= 6) {
                    state = 2;
                    goto set;
                }
            }
            state = 23;
            goto set;
        }
        if (sick == i || villagerB == i) {
            state = 2;
            goto set;
        }
        if (npc->status.isBoxed || npc->status.hasMoved) {
            state = 2;
            goto set;
        }
        {
            SvPlayer* current = Func3091F0(Func3091E4());
            if (current != NULL) {
                SvNpc* town = GetGardenPlus()->data.npcData.npcs;
                const s32 index = FindVillagerIndex(&npc->npc, town, 10);
                const SvNpcHomeHistory* history = Func309D90(npc, &current->playerInfo);
                if (history != NULL) {
                    const bool isMatch = static_cast<s8>(SvNpcData::FromNpcs(town)->unk_0x19766) == index;
                    if (isMatch) {
                        if (!history->flags.unk_0x2_1) {
                            state = 0;
                            goto set;
                        }
                    } else if (history->flags.unk_0x2_1 && !history->flags.unk_0x6_1 && !history->flags.unk_0x6_3) {
                        state = 0;
                        goto set;
                    }
                }
            }
        }
        {
            SvNpc* town = GetGardenPlus()->data.npcData.npcs;
            const s32 index = FindVillagerIndex(&npc->npc, town, 10);
            SvNpcDataUnk173A4* other = &SvNpcData::FromNpcs(town)->unk_0x173CA;
            if (Func309DC8(&other->unk_0x16) && other->unk_0x16.villager == index && !Func3097CC(other) &&
                Func309DDC(other)) {
                state = 2;
                goto set;
            }
        }
        if (isAprilFools && IsNpcNmlRecordUnk44Bit(record, 7)) {
            state = 2;
            goto set;
        }
        if (IsNpcNmlRecordUnk44Bit(record, 3)) {
            state = 3;
            goto set;
        }
        if (IsNpcNmlRecordUnk44Bit(record, 4)) {
            state = 2;
            goto set;
        }
        {
            SvNpcHomeHistory* history = player != NULL ? Func30A1C4(npc, &player->playerInfo) : NULL;
            if (npc->unk_0x250E == 0) {
                state = 0;
                goto set;
            }
            if (player != NULL) {
                if (history == NULL || !history->flags.unk_0x6_7 || !player->playerFlags.finishedFirstDay) {
                    state = 2;
                    goto set;
                }
                SvPlayer* current = Func3091F0(Func3091E4());
                if (current != NULL) {
                    const SvNpcHomeHistory* own = Func309D90(npc, &current->playerInfo);
                    SvTownId* town = &GetGardenData()->townData.townData1;
                    if (own == NULL || !own->flags.unk_0x6_7) {
                        GetGardenPlus()->data.players.GetIndex(current);
                        state = 2;
                        goto set;
                    }
                    if (current->playerFlags.unk_0x5_2 && !IsSameTownId(town, &own->unk_0xC0)) {
                        state = 2;
                        goto set;
                    }
                }
            }
        }
        {
            const s32 kind = kinds.PickRandom();
            if (kind != 0) {
                kinds.Remove(kind);
            }
            switch (kind) {
            case 0:
                state = 2;
                break;
            case 1:
                npc->unk_0x250F = 5;
                ResetUnknown94E948();
                continue;
            case 2:
                state = 6;
                break;
            case 3: {
                // a place that is not one of the rooms 10..20
                BitSet32 states(24, 0);
                Func30A270(&states, 1);
                states.Remove(13);
                states.Remove(14);
                states.Remove(15);
                states.Remove(10);
                states.Remove(11);
                states.Remove(12);
                states.Remove(16);
                states.Remove(17);
                states.Remove(18);
                states.Remove(19);
                states.Remove(20);
                if (states.count <= 0) {
                    state = 2;
                    break;
                }
                npc->unk_0x250F = states.PickRandom();
                if (npc->unk_0x250F == 5) {
                    ResetUnknown94E948();
                }
                continue;
            }
            case 4: {
                // a place that is not 8, 9, 21 or 22
                BitSet32 states(24, 0);
                Func30A270(&states, 1);
                states.Remove(8);
                states.Remove(9);
                states.Remove(21);
                states.Remove(22);
                if (states.count <= 0) {
                    state = 2;
                    break;
                }
                npc->unk_0x250F = states.PickRandom();
                if (npc->unk_0x250F == 5) {
                    ResetUnknown94E948();
                }
                continue;
            }
            default:
                state = 2;
                break;
            }
        }
    set:
        npc->unk_0x250F = state;
    }
}

// (in the table of the day states: on a fine day without an event, when the request unk_0x8DFA of the current player is
// not set, a random villager of the set with unk_0x250E 1 gets the state 4 and the request is set up)
// 0x0010D574 (name is ours)
void SvNpc::Func10D574(BitSet32* villagers)
{
    SvNpc* npcs = this;
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    if (weather::GetTodayForecast() != weather::FORECAST_FINE) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
    if (Func309DC8(request)) {
        return;
    }
    BitSet32 set;
    set = *villagers;
    for (u32 i = 0; i < 10; i++) {
        SvNpc* npc = &npcs[i];
        if (!(Func2FE4C0(npc) && npc->unk_0x250E == 1)) {
            set.Remove(i);
        }
    }
    const s32 index = AssignRandomVillagerState(&set, 4);
    if (index == -1) {
        return;
    }
    villagers->Remove(index);
    Func30A834(request);
}

// (the villager leaves the town, Func3110F4) the villager id goes to the front of the list SvNpcData::unk_0x1765A of the
// villagers that left (newest first; an older entry of the same villager is removed and the list closed up)
// 0x0010D68C (name is ours)
void PushMovedOutVillager(SvNpc* npcs, u16 villagerId)
{
    if (villagerId == 0xFFFF) {
        return;
    }
    u16* ids = SvNpcData::FromNpcs(npcs)->unk_0x1765A;
    for (u32 i = 0; i < 16; i++) {
        if (ids[i] == villagerId) {
            ids[i] = 0xFFFF;
            u16 copy[16];
            memcpy(copy, ids, sizeof(copy));
            for (u32 j = 0; j < 16; j++) {
                ids[j] = 0xFFFF;
            }
            u32 num = 0;
            for (u32 j = 0; j < 16; j++) {
                if (copy[j] != 0xFFFF) {
                    ids[num++] = copy[j];
                }
            }
            break;
        }
    }
    for (s32 i = 15; i > 0; i--) {
        ids[i] = ids[i - 1];
    }
    ids[0] = villagerId;
}

// (the villager of SvNpcData::unk_0x19766 is boxed up: 0 without a valid villager; else after the days of unk_0x19765,
// or without them after 7 days counted in unk_0x19764 (10 with the state unk_0x2_0 == 2, with a player whose record has
// the band 0 or 1 (then a villager in the state 0 starts again: unk_0x19766 -1 at 10 days or more, the count from 0), or
// in the state 0 with Func30AA74), the villager gets isBoxed and loses unk_0x19766 (2; past the limit the moving-out
// villager is removed, RemoveMovingOutVillager); else 1. days is not used)
// 0x0010D754
s32 Func10D754(SvNpc* npcs, s32 days)
{
    (void)days;
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    const u32 index = static_cast<s8>(data->unk_0x19766);
    SvNpc* npc = index < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !Func2FE4C0(npc)) {
        return 0;
    }
    s32 result = 1;
    const u32 state = npc->status.unk_0x2_0;
    s32 counter = data->unk_0x19764;
    s32 limit = state == 2 ? 10 : 7;
    bool isFound = false;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = Func302030(&GetGardenPlus()->data.players, static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
        if (history == NULL) {
            continue;
        }
        const u32 value = history->unk_0xB9_1;
        s32 band;
        for (band = 0; band < 6; band++) {
            if (g_Unknown88FC68[band] <= value) {
                break;
            }
        }
        if (band < 6 && static_cast<u8>(band) <= 1) {
            limit = 10;
            isFound = true;
            if (npc->status.unk_0x2_0 == 0) {
                if (static_cast<u32>(counter) >= 10) {
                    data->unk_0x19766 = -1;
                    data->unk_0x19764 = 0;
                }
                counter = 0;
            }
            break;
        }
    }
    if (!isFound && state == 0 && Func30AA74(npc)) {
        limit = 10;
    }
    const s32 rest = static_cast<s8>(data->unk_0x19765);
    if (rest >= 0 ? rest == 0 : counter >= limit) {
        ClearNpcStatusUnk2_0(npc);
        npc->status.isBoxed = 1;
        npc->status.hasMoved = 0;
        npc->unk_0x250E = 1;
        npc->unk_0x250F = 2;
        data->unk_0x19766 = -1;
        data->unk_0x19764 = 0;
        if (counter > limit) {
            data->unk_0x19764 = 1;
            data->unk_0x19765 = 0;
            RemoveMovingOutVillager(npcs);
        }
        data->isMovingToAnotherTown = 0;
        result = 2;
    }
    Func30916C(npcs);
    return result;
}

// 0x0010D8CC (name is ours)
void ResetNpcNmlRecordBits(SvNpc* npcs, s32 days)
{
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        // the ten fields of the bits at 0x1E
        for (s32 field = 0; field < 10; field++) {
            switch (field) {
            case 0:
                record->bits1E = (record->bits1E >> 4) << 4;
                break;
            case 1:
                record->bits1E &= 0xEF;
                break;
            case 2:
                record->bits1E &= 0xDF;
                break;
            case 3:
                record->bits1E &= 0xBF;
                break;
            case 4:
                record->bits1E &= 0x7F;
                break;
            case 5:
                record->bits1F = (record->bits1F >> 1) << 1;
                break;
            case 6:
                record->bits1F &= 0xFD;
                break;
            case 7:
                record->bits1F &= 0xFB;
                break;
            case 8:
                record->bits1F &= 0xC7;
                break;
            case 9:
                record->bits1F &= 0xBF;
                break;
            }
        }
        if (days != 0) {
            Func51E8B8(record);
        }
        if (Func51D728()) {
            NpcNmlRecord::Func309828(record, 18, true);
        }
    }
}

// 0x0010D980 (name is ours)
void UpdateVillagerRecordsDay(SvNpc* npcs, s32 days)
{
    UpdateSicknessDay(npcs, days);
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    Func30AAE4(&data->unk_0x173CA, days);
    Func30AAE4(&data->unk_0x173A4, days);
    Func5BC7D4(&data->unk_0x173F0, days);
    Func5BCCCC(&data->unk_0x1764E);
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(static_cast<u8>(i)));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        Func5BDC5C(&player->unk_0x8D4C, days);
        if (days != 0) {
            Func5BE444(&player->unk_0x8D6C);
        }
        Func5BDE58(&player->unk_0x8D5C, days);
        Func30AC84(&player->unk_0x8D84, player, days);
        Func112E48(&player->unk_0x8DFA, days, i);
        Func5BD81C(&player->unk_0x8E08, days, player);
    }
}

// 0x0010DBA0 (name is ours)
void UpdateVillagersAtHome(SvNpc* npcs, bool isNewDay)
{
    if (isNewDay) {
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (Func302050(&npc->npc) && npc->unk_0x250E == 0) {
                NpcNmlRecord* record = Func2FE4A0(i);
                if (record != NULL) {
                    record->unk_0x44 = 0;
                }
            }
        }
    }
    g_NpcDayState.unk_0x0 = 0;
    // half of the villagers (rounded up) stay at home
    s32 num = 0;
    {
        SvNpc* npc = npcs;
        for (u32 i = 0; i < 10; i++, npc++) {
            if (Func302050(&npc->npc)) {
                num++;
            }
        }
    }
    s32 left = static_cast<u32>(num + 1) >> 1;
    SvPlayer* player = Func3091F0(Func3091E4());
    if (isNewDay && player != NULL && player->playerFlags.peteIntroduction &&
        event::IsActive(event::EVENT_ID_PLAYER_BIRTHDAY)) {
        MarkTopVillagersOfYear(npcs);
    }
    BitSet32 candidates(10, 0);
    BitSet32 chosen(10, 0);
    event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY);
    Func110E38(npcs, &candidates, &chosen, &left);
    while (chosen.count > left) {
        chosen.Remove(chosen.PickRandom());
    }
    // the chosen ones first, then random candidates
    if (chosen.count != 0) {
        do {
            const s32 index = chosen.GetNth(0);
            chosen.Remove(index);
            SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
            if (npc != NULL && Func2FE4C0(npc) && npc != NULL) {
                npc->unk_0x250E = 0;
                candidates.Remove(index);
                left--;
            }
        } while (chosen.count != 0);
    }
    while (left > 0 && candidates.count != 0) {
        const s32 index = candidates.PickRandom();
        SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
        if (npc != NULL && Func2FE4C0(npc) && npc != NULL) {
            npc->unk_0x250E = 0;
            candidates.Remove(index);
            left--;
        }
    }
    const u8 event = event::Func308E74();
    bool isEvent = false;
    if (event == event::EVENT_ID_FISHING_TOURNEY || event == event::EVENT_ID_HARVEST_FESTIVAL ||
        event == event::EVENT_ID_FIREWORKS_SHOW || event == event::EVENT_ID_BUG_OFF) {
        isEvent = true;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    s32 villagerA = -1;
    s32 villagerB = -1;
    SvNpcDataUnk173A4* recordA = &data->unk_0x173CA;
    if (Func309DC8(&recordA->unk_0x16) && Func758700(recordA) && !Func3097CC(recordA)) {
        villagerA = recordA->unk_0x16.villager;
    }
    SvNpcDataUnk173A4* recordB = &data->unk_0x173A4;
    if (Func309DC8(&recordB->unk_0x16) && !Func3097CC(recordB)) {
        villagerB = recordB->unk_0x16.villager;
    }
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc) || npc->unk_0x250E != 0) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record == NULL) {
            continue;
        }
        if (isEvent) {
            record->unk_0x44 |= 1;
        }
        if (villagerA == i) {
            record->unk_0x44 |= 4;
            if (Func309DDC(recordA)) {
                npc->unk_0x250F = 2;
            }
        }
        if (villagerB == i) {
            record->unk_0x44 |= 2;
        }
    }
    Func10F458(npcs);
    if (!isEvent) {
        Func110A7C(npcs);
    }
    Func309100(npcs);
    Func10F568(npcs);
}

// 0x0010DEA0 (name is ours)
void Func10DEA0(SvNpc* npcs)
{
    SvNpcDataUnk173F0* record = &SvNpcData::FromNpcs(npcs)->unk_0x173F0;
    if (!Func309DC8(&record->unk_0x46)) {
        return;
    }
    if (Func2FF70C(&GetGardenData()->players, &record->unk_0x0) &&
        record->unk_0x46.unk_0x9 == 4 &&
        !record->unk_0x52.IsEmpty()) {
        return;
    }
    ClearNpcDataUnk173F0(record);
}

// 0x0010DEE4 (name is ours)
void SvNpc::Func10DEE4(BitSet32* villagers)
{
    SvNpc* npcs = this;
    if (!Func309DC8(&SvNpcData::FromNpcs(npcs)->unk_0x173A4.unk_0x16) && event::Func308E74() == event::EVENT_ID_NONE) {
        AssignRandomVillagerState(villagers, Func2FF638(2) ? 15 : 14);
    }
}

namespace {
// the bit of the save number in the status bits 3..6 of the villager (SvNpcStatus::unk_0x0_3)
DECOMP_ALWAYS_INLINE void ClearStatusPlayerBit(SvNpcStatus* status, u32 saveNo)
{
    if (saveNo < 4) {
        status->unk_0x0_3 &= ~(1 << saveNo);
    }
}
} // namespace

// 0x0010DF18
void Func10DF18(SvNpc* npcs, u32 saveNo)
{
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (Func302050(&npc->npc) && saveNo < 4) {
            ClearStatusPlayerBit(&npc->status, saveNo);
        }
    }
}

// (the villagers that moved in (hasMoved) are boxed and enter the town history, not on December 24; after more than one
// day both bits are cleared again)
// 0x0010DF60 (name is ours)
void UpdateMovedInVillagers(SvNpc* npcs, s32 days)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc) || !npc->status.hasMoved) {
            continue;
        }
        npc->status.unk_0x1_1 = 0;
        if (!npc->status.isBoxed) {
            if (date->month == 12 && date->day == 24) {
                continue;
            }
            npc->status.isBoxed = 1;
            GetGardenData()->townData.history.AddVillager(i);
            if (days <= 1) {
                continue;
            }
        }
        npc->status.isBoxed = 0;
        npc->status.hasMoved = 0;
    }
}

// (the villagers who are not busy stay at home (unk_0x250F 0), at most three of the free ones go out)
// 0x0010DFE0 (name is ours)
void UpdateVillagersStayAtHome(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    SvNpcDataUnk173A4* recordA = &data->unk_0x173CA;
    Func30B3B4(recordA);
    SvNpcDataUnk173A4* recordB = &data->unk_0x173A4;
    Func30B3B4(recordB);
    Func2FE520(-1);
    Func30B458(0);
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    if (info != NULL) {
        Func814E7C(info->villagersInTown, false);
    }
    BitSet32 free(10, 0);
    s32 num = 0;
    SvNpcDataUnk173F0* record = &data->unk_0x173F0;
    bool isRecordSet = false;
    if (record->unk_0x46.unk_0x9 < 4) {
        isRecordSet = true;
    }
    s32 villagerA = -1;
    s32 villagerB = -1;
    if (!Func3097CC(recordA)) {
        villagerA = recordA->unk_0x16.villager;
    }
    if (!Func3097CC(recordB)) {
        villagerB = recordB->unk_0x16.villager;
    }
    s32 villagerC = -1;
    s32 villagerD = -1;
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player != NULL) {
        SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
        if (Func3097A8(request)) {
            villagerC = request->unk_0xC;
        }
        if (player->unk_0x8F77.unk_0x11_6 && !player->unk_0x8F77.unk_0x11_7) {
            villagerD = player->unk_0x8F77.unk_0x11_2;
        }
    }
    for (s32 i = 0; i < 10; i++) {
        if (i == villagerD) {
            continue;
        }
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc == NULL || !Func2FE4C0(npc) || npc == NULL) {
            continue;
        }
        NpcNmlRecord* nml = Func2FE4A0(i);
        if ((nml != NULL && Func309A70(nml) >= 0) || FindBirthdayVillager(i) >= 0) {
            npc->unk_0x250F = 2;
            continue;
        }
        if (npc->unk_0x250E == 0) {
            if (info != NULL) {
                Func814E98(info->villagersInTown, i);
            }
            npc->unk_0x250F = 0;
            num++;
            if (i == villagerA || i == villagerB || i == villagerC) {
                continue;
            }
            if (isRecordSet && Func757A98(record, i) != 3) {
                continue;
            }
            free.Add(i);
        }
        if (npc->unk_0x250F == 3 || npc->unk_0x250F == 5 || npc->unk_0x250F == 6) {
            npc->unk_0x250F = 2;
        }
    }
    while (num > 3) {
        const s32 index = free.PickRandom();
        SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
        if (npc != NULL && Func2FE4C0(npc) && npc != NULL) {
            npc->unk_0x250F = 2;
            free.Remove(index);
            num--;
            if (info != NULL) {
                Func814EC0(info->villagersInTown, index);
            }
        }
    }
    Func1ADB80();
}

// 0x0010E20C (name is ours)
void Func10E20C(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    Func30B4E8(&data->unk_0x173CA);
    Func30B4E8(&data->unk_0x173A4);
}

namespace {
// the villager of the index if it is a valid villager (NULL otherwise)
DECOMP_ALWAYS_INLINE SvNpc* GetValidVillager(SvNpc* npcs, s32 index)
{
    SvNpc* npc = static_cast<u32>(index) < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !Func2FE4C0(npc)) {
        return NULL;
    }
    return npc;
}
} // namespace

// (a random villager with a furniture item of the type 1 or 2 (GetFurnitureType) in the room and a random interior item)
// 0x0010E22C (name is ours)
void Func10E22C(SvNpc* npcs)
{
    BitSet32 villagers(10, 0);
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<u32>(i) < 10 ? &npcs[i] : NULL;
        if (npc == NULL || !Func2FE4C0(npc) || npc == NULL) {
            continue;
        }
        for (s32 j = 0; j < 10; j++) {
            SvFgName item = Func30B5A8(npc, j);
            if (Func30B658(&item)) {
                const u32 type = GetFurnitureType(&item);
                if (type == 1 || type == 2) {
                    villagers.Add(i);
                    break;
                }
            }
        }
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    data->unk_0x1976B = villagers.PickRandom();
    SvFgNameSet set;
    set.AddInteriorOfPick(5, false, true, true, true);
    SvFgName item = PickFgName(&set);
    data->unk_0x196FE = GetFgNameId(&item);
}

// (a copy of Func119010: SvNpcData::unk_0x173A4 (Func30B848 14/15) or unk_0x173CA (16/17) for the villager; host only)
// 0x0010E310 (name is ours)
SvNpcDataUnk173A4* Func10E310(SvNpc* npcs, AcNpcNml* npc)
{
    if (!netgame::IsHost()) {
        return NULL;
    }
    if (npc != NULL && npc->m_pSvNpc != NULL) {
        switch (Func30B848(npcs, &npc->m_pSvNpc->npc)) {
        case 14:
        case 15:
            return &SvNpcData::FromNpcs(npcs)->unk_0x173A4;
        case 16:
        case 17:
            return &SvNpcData::FromNpcs(npcs)->unk_0x173CA;
        }
    }
    return NULL;
}

// 0x0010E35C
bool Func10E35C(u16 villagerId)
{
    for (s32 i = 0; i < 10; i++) {
        if (g_Unknown95D250[i] == villagerId) {
            return true;
        }
    }
    return false;
}

// (the item the villager carries (unk_0x8E6) for the day: the net on the Bug-Off, the fishing rod on the Fishing
// Tourney, the umbrella in the rain; returns 0: nothing to do, 1: it already carries it, 2: it was changed)
// 0x0010E388 (name is ours)
u32 UpdateVillagerHeldItem(SvNpc* npcs, s32 index)
{
    SvPlayer* host = SvGetNetPlayer(static_cast<netgame::PlayerNo>(0));
    if (host != NULL && !host->playerFlags.finishedFirstDay) {
        return 0;
    }
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc == NULL) {
        return 0;
    }
    SvFgName item(SvFgName::s_Empty);
    SvFgName* held = &npc->unk_0x8E6;
    const u32 place = Func30B9F4(npcs, &npc->npc);
    time::GetCurrentDate();
    const u8 event = event::Func308E74();
    const u8 other = Func30BA74();
    switch (event) {
    case event::EVENT_ID_BUG_OFF:
        if (event::IsActive(event)) {
            if (Func309C6C(event, time::GetCurrentDate())) {
                item = SvFgName(SvFgName::NAME_NET);
                goto check;
            }
            goto empty;
        }
        break;
    case event::EVENT_ID_FISHING_TOURNEY:
        if (event::IsActive(event)) {
            if (Func309C6C(event, time::GetCurrentDate())) {
                item = SvFgName(SvFgName::NAME_FISHING_ROD);
                goto check;
            }
            goto empty;
        }
        break;
    case event::EVENT_ID_HALLOWEEN:
        if (event::IsActive(event)) {
            goto empty;
        }
        break;
    case event::EVENT_ID_FIREWORKS_SHOW:
    case event::EVENT_ID_FESTIVALE:
    case event::EVENT_ID_COUNTDOWN:
        if (Func309C6C(event, time::GetCurrentDate())) {
            goto empty;
        }
        if (event == event::EVENT_ID_COUNTDOWN) {
            if (Func309C6C(event, time::GetCurrentDate()) || event::IsAfterEnd(event, time::GetCurrentDate())) {
                goto empty;
            }
        }
        break;
    }
    switch (other) {
    case event::EVENT_ID_NEW_YEARS_DAY:
        if (Func309C6C(other, time::GetCurrentDate())) {
            goto empty;
        }
        break;
    case event::EVENT_ID_BEAN_DAY:
        if (event::IsActive(other)) {
            if (held->IsName(SvFgName::NAME_BEANS) || held->IsEmpty()) {
                return 0;
            }
            goto empty;
        }
        break;
    }
    if (place != 3) {
        goto empty;
    }
    if (BsWeatherRain::GetDropCount() > 0) {
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
        if (entry != NULL && entry->race == RACE_FROG) {
            goto empty;
        }
        item = GetNpcUmbrella(npc);
        goto check;
    }
    if (held->GetKind() != item::KIND_UMBRELLA) {
        return 0;
    }
empty:
    item = SvFgName::s_Empty;
check:
    if (Func2FE704(&item, held)) {
        return 1;
    }
    if (item.IsEmpty() || Func30BB68(&item)) {
        *held = item;
    }
    return 2;
}

// (a random villager of the villagers gets the talk topic 6 for tomorrow, when no event is on and tomorrow is no event
// day of the kind 0)
// 0x0010E59C (name is ours)
void SvNpc::Func10E59C(BitSet32* villagers)
{
    SvNpc* npcs = this;
    nn::fnd::DateTimeParameters tomorrow = *time::GetCurrentDate();
    event::AddDays(&tomorrow, 1);
    if (event::Func308E74() != event::EVENT_ID_NONE || event::IsEventDayOfKind(tomorrow, 0)) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || Func309DC8(&player->unk_0x8D84)) {
        return;
    }
    BitSet32 left;
    left = *villagers;
    while (left.count != 0) {
        const s32 index = left.PickRandom();
        NpcNmlRecord* record = Func2FE4A0(index);
        SvNpc* npc = GetValidVillager(npcs, index);
        if (record != NULL && npc != NULL) {
            record->unk_0x24 = 6;
            villagers->Remove(index);
            return;
        }
        left.Remove(index);
    }
}

// 0x0010CCA8 (name is ours)
void Func10CCA8(SvNpc* npcs)
{
    Func309100(npcs);
    Func30916C(npcs);
}

// (the state 0 goes to a random villager when no event is on and the request unk_0x8D4C of the player is not set; in
// the table 0x0095D264)
// 0x0010DA40 (name is ours)
void SvNpc::Func10DA40(BitSet32* villagers)
{
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player != NULL && !Func309DC8(&player->unk_0x8D4C)) {
        AssignRandomVillagerState(villagers, 0);
    }
}

// (the state 2 goes to a random villager when no event is on, the request unk_0x8D5C of the player is not set and the
// town has a fruit tree with ripe fruit; in the table 0x0095D264)
// 0x0010DA74 (name is ours)
void SvNpc::Func10DA74(BitSet32* villagers)
{
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || Func309DC8(&player->unk_0x8D5C)) {
        return;
    }
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    for (s32 z = 16; z < 80; z++) {
        for (s32 x = 16; x < 96; x++) {
            const SvFgName* item = field->GetFg(x, z, 0);
            if (item != NULL && IsGrownFruitTree(item) && item->IsFruitRipe()) {
                AssignRandomVillagerState(villagers, 2);
                return;
            }
        }
    }
}

// (the state 16 or 17 goes to a random villager when the record unk_0x173CA is not set and no event is on; in the
// table 0x0095D264)
// 0x0010DAF4 (name is ours)
void SvNpc::Func10DAF4(BitSet32* villagers)
{
    SvNpc* npcs = this;
    if (!Func309DC8(&SvNpcData::FromNpcs(npcs)->unk_0x173CA.unk_0x16) && event::Func308E74() == event::EVENT_ID_NONE) {
        AssignRandomVillagerState(villagers, Func2FF638(2) ? 17 : 16);
    }
}

// (clears what Func10E22C sets)
// 0x0010DB28 (name is ours)
void Func10DB28(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    data->unk_0x196FE = SvFgName::NAME_EMPTY;
    data->unk_0x1976B = -1;
}

// (the letters of the save number are cleared at all villagers)
// 0x0010DB4C
void Func10DB4C(SvNpc* npcs, u32 saveNo)
{
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = GetValidVillager(npcs, i);
        if (npc != NULL && saveNo < 4) {
            npc->letter[saveNo].Clear();
        }
    }
}

// (a villager with a time capsule of the player is chosen (SvNpcData::unk_0x1744C.unk_0x200) by a chance growing with the days
// since the time capsules; nothing without a free unit in the town)
// 0x0010E694 (name is ours)
void Func10E694(SvNpc* npcs, BitSet32* villagers, bool hasFreeUnit)
{
    if (!hasFreeUnit) {
        return;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    SvTimeCapsuleList* capsules = &data->unk_0x1744C;
    if (!Func75739C(capsules, Func3091F0(Func3091E4())) || event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    BitSet32 set;
    set = *villagers;
    if (!Func757640(capsules, &set)) {
        return;
    }
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date;
    s32 chance;
    if (Func757434(capsules, &date)) {
        SvPlayer* player = netgame::Func3038EC(0);
        if (player != NULL) {
            chance = (player->unk_0x8F28 - 7) * 20;
        } else {
            chance = 0;
        }
    } else {
        s32 passed = time::Func2FD4D8(today, &date, true);
        if (passed < 0) {
            passed = 0;
        }
        chance = (passed - 4) * 5;
        if (chance > 50) {
            chance = 50;
        }
    }
    // (signed comparison in the original)
    if (static_cast<s32>(Func2FF638(100)) < chance) {
        const s32 index = set.PickRandom();
        data->unk_0x1744C.unk_0x200 = index;
        villagers->Remove(index);
    }
}

// 0x0010E770 (name is ours)
void Func10E770(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    if (data->unk_0x172F4_2 < 3) {
        data->unk_0x172F4_2 = 3;
        data->unk_0x1976A = 0;
        Func30C3A0(npcs, data->unk_0x1767A.unk_0x0.villagerId);
    }
}

// (the day data of the villagers are cleared, then half of the free villagers (at most five) stay at home)
// 0x0010E7A8
void Func10E7A8(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    data->sickness.Clear();
    ClearNpcDataUnk173A4(&data->unk_0x173A4);
    ClearNpcDataUnk173A4(&data->unk_0x173CA);
    ResetNpcDataUnk173F0(&data->unk_0x173F0);
    ClearNpcDataUnk1744C(&data->unk_0x1744C);
    Func30C5E4(&data->unk_0x1764E);
    ClearNpcDataUnk1767A(&data->unk_0x1767A);
    ClearNpcDataUnk1767A(&data->unk_0x185F6);
    ClearNpcDataUnk19574List(data->unk_0x19574);
    ClearNpcDataUnk19574List(data->unk_0x19634);
    data->unk_0x1976B = -1;
    BitSet32 free(10, 0);
    s32 left = 5;
    SvPlayer* player = Func3091F0(Func3091E4());
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc)) {
            continue;
        }
        npc->unk_0x250E = 1;
        if (!npc->status.isBoxed && !npc->status.hasMoved) {
            free.Add(i);
        }
        if (player != NULL) {
            SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
            if (history != NULL) {
                history->unk_0xBA_1 = 0;
                history->unk_0xBA_4 = 0;
            }
        }
    }
    while (left > 0 && free.count != 0) {
        const s32 index = free.PickRandom();
        SvNpc* chosen = GetValidVillager(npcs, index);
        if (chosen != NULL) {
            chosen->unk_0x250E = 0;
            free.Remove(index);
            left--;
        }
    }
    npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (Func302050(&npc->npc)) {
            npc->unk_0x250F = npc->unk_0x250E != 0 ? 2 : 0;
        }
    }
    NpcNetPacketMgr::s_pInstance->ClearRecords0To9();
}

// (in a player house: one of the villagers AcNpcIn passes the test of the module function 0x0014FCC8)
// 0x0010E958 (name is ours)
bool Func10E958()
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        return false;
    }
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr == NULL) {
        return false;
    }
    for (u32 i = 0; i < 10; i++) {
        AcNpc* npc = mgr->FindNpcByName(i, PROC_AC_NPC_IN);
        if (npc != NULL && Func14FCC8(npc)) {
            return true;
        }
    }
    return false;
}

namespace {
// the band 0..5 of a value by the six limits of the table 0x0088FC68 (like Func1141BC, embedded)
DECOMP_ALWAYS_INLINE u8 GetValueBand(u32 value)
{
    for (s32 i = 0; i < 6; i++) {
        if (g_Unknown88FC68[i] <= value) {
            return static_cast<u8>(i);
        }
    }
    return 5;
}
} // namespace

// (the daily update of the villagers)
// 0x0010EA0C
void Func10EA0C(SvNpc* npcs, s32 days, bool isWhilePlaying)
{
    SvPlayerData* players = &GetGardenData()->players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player != NULL) {
            SvPlayerUnk8EBE* data = &player->filledWithFF;
            for (s32 j = 0; j < 11; j++) {
                Func5BECC4(data, player, static_cast<u8>(j), days);
            }
        }
    }
    ResetNpcNmlRecordBits(npcs, days);
    ClearBirthdayVillagers();
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = GetValidVillager(npcs, i);
        if (npc != NULL && IsVillagerBirthday(npc, NULL)) {
            AddBirthdayVillager(i);
        }
    }
    if (days != 0) {
        const bool wasSet = g_NpcDayState.unk_0x2;
        Func30C97C(npcs, days, isWhilePlaying);
        if (wasSet && !isWhilePlaying) {
            Func30B458(1);
        }
        // in December until the 24th the item unk_0x8EA of the villagers of another year is cleared
        nn::fnd::DateTimeParameters date;
        time::Func3004A8(&date);
        if (date.month == 12 && date.day <= 24) {
            SvNpc* npc = npcs;
            for (s32 i = 0; i < 10; i++, npc++) {
                if (npc->unk_0x2490 != date.year) {
                    npc->unk_0x8EA = SvFgName::s_Empty;
                }
            }
        }
        const bool flag = wasSet && isWhilePlaying;
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (Func302050(&npc->npc)) {
                Func30CCD0(npc, days, flag);
            }
        }
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player == NULL || !player->playerInfo.IsValid()) {
                continue;
            }
            u32 villagers = 0;
            if (days > 0 && player->playerInfo.IsValid()) {
                SvNpc* npc = npcs;
                for (s32 j = 0; j < 10; j++, npc++) {
                    if (!Func302050(&npc->npc)) {
                        continue;
                    }
                    SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
                    if (history == NULL || !history->unk_0x0.IsValid()) {
                        continue;
                    }
                    const u8 band = GetValueBand(history->unk_0xB9_1);
                    if (AnswerPlayerLetters(history->playerLetters, days, band, npc, player)) {
                        villagers |= 1 << j;
                    }
                }
            }
            const u32 index = Func10F1E4(npcs, player);
            if (index < 10) {
                villagers |= 1 << index;
            }
            if (isWhilePlaying) {
                Func1119C0(npcs, player, villagers);
            }
        }
        npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (!Func302050(&npc->npc)) {
                continue;
            }
            for (u32 j = 0; j < 16; j++) {
                SvNpcHomeHistory* history = &npc->home[j];
                if (history != NULL && history->unk_0x0.IsValid()) {
                    history->playerLetters[0].SetWord(g_Unknown88FC64.GetWord());
                    history->playerLetters[1].SetWord(g_Unknown88FC64.GetWord());
                    history->playerLetters[2].SetWord(g_Unknown88FC64.GetWord());
                    history->playerLetters[3].SetWord(g_Unknown88FC64.GetWord());
                }
            }
        }
        Func10E22C(npcs);
        if (days > 0) {
            // the villagers give bells to the Public Works Project
            void* project = Func30CEDC();
            if (Func767228()) {
                SvPlayer* host = netgame::Func3038EC(0);
                if (host != NULL) {
                    u32 bells = 0;
                    for (s32 j = 0; j < 10; j++) {
                        SvNpc* villager = GetValidVillager(npcs, j);
                        if (villager == NULL) {
                            continue;
                        }
                        const SvNpcHomeHistory* history = Func309D90(villager, &host->playerInfo);
                        if (history != NULL && history->unk_0xBC_7) {
                            bells += history->unk_0xB9_1;
                        }
                    }
                    if (static_cast<u32>(GetNextPwpRemainingBells()) > bells && bells != 0) {
                        Func6A5CC4(project, bells);
                    }
                }
            }
        }
    } else if (g_NpcDayState.unk_0x2) {
        Func30C97C(npcs, 0, isWhilePlaying);
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (Func302050(&npc->npc)) {
                Func30CCD0(npc, days, isWhilePlaying);
            }
        }
    }
    {
        SvNpc* npc = npcs;
        for (s32 i = 0; i < 10; i++, npc++) {
            if (!Func302050(&npc->npc)) {
                continue;
            }
            NpcNmlRecord* record = FindNpcNmlRecord(npc);
            if (record != NULL) {
                Func30C798(&record->counter.value, npc, NULL);
            }
        }
    }
    netgame::NpcInfo info;
    netgame::CopyNpcInfo(npcs, &info, 0);
    netgame::CloseSession();
    netgame::LoadNpcInfo(&info, static_cast<netgame::PlayerNo>(0));
}

// (the state 5 goes to a random villager when no event is on and the request unk_0x8D6C of the player is not set; in
// the table 0x0095D264)
// 0x0010ED9C (name is ours)
void SvNpc::Func10ED9C(BitSet32* villagers)
{
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player != NULL && !Func309DC8(&player->unk_0x8D6C)) {
        AssignRandomVillagerState(villagers, 5);
    }
}

// (the villager leaves the town, Func3110F4; npcs is not used) each player of the town with a record at the villager and
// a band (of unk_0xB9_1) below 5 gets the letter NPC_LETTER_MOVE; the band 0 brings the photo of the villager. A letter
// that cannot be sent is kept for the player (kind 7)
// 0x0010EDD0 (name is ours)
void SendMoveOutLetters(SvNpc* npcs, SvNpc* npc)
{
    (void)npcs;
    SvPlayerData* players = &GetGardenData()->players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        const SvPersonalId* id = &player->playerInfo;
        SvNpcHomeHistory* record = Func30A1C4(npc, id);
        if (record == NULL) {
            continue;
        }
        const u8 band = GetValueBand(record->unk_0xB9_1);
        if (band >= 5) {
            continue;
        }
        SvMail mail;
        SvFgName present(SvFgName::s_Empty);
        if (band == 0) {
            present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PIC_OF_CYRANO + npc->npc.GetVillagerId()));
        }
        Func30D044(&mail, npc->npc.villagerId, id, NPC_LETTER_MOVE, present, -1);
        if (!Func30D88C(npc, &mail, id, 3, 0, NULL)) {
            Func30D960(&player->filledWithFF, 7, npc->npc.villagerId, !present.IsEmpty(), 0);
        }
    }
}

// 0x0010EEE8 (name is ours)
void Func10EEE8(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    const u32 index = static_cast<s8>(data->unk_0x19766);
    SvNpc* npc = index < 10 ? &npcs[index] : NULL;
    if (npc == NULL || !Func2FE4C0(npc)) {
        data->unk_0x19765 = -1;
        return;
    }
    if (static_cast<s8>(data->unk_0x19765) >= 0) {
        return;
    }
    const s32 days = Func30AA74(npc) ? 10 : 7;
    data->unk_0x19765 = days - data->unk_0x19764;
}

// 0x0010F0AC
void Func10F0AC(SvNpc* npcs, s32 days, bool isWhilePlaying)
{
    Func30DC88();
    Func2FE520(-1);
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    if (days != 0) {
        if (Func5B7F24(npcs, days) && static_cast<s8>(data->unk_0x19766) < 0) {
            data->unk_0x19764 = 0;
        }
        Func5B7CA4(npcs, days);
        ClearNpcDataUnk19574List(data->unk_0x19574);
        ClearNpcDataUnk19574List(data->unk_0x19634);
    }
    Func5BBD8C(&data->unk_0x1744C, days);
    stage::SetOffset(1, 0);
}

// 0x0010F11C (name is ours)
void Func10F11C(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    data->unk_0x172F4_4 = 1;
    data->unk_0x172F4_0 = 2;
}

// (unk_0x19764 counts the days up to 127, unk_0x19765 counts down to 0)
// 0x0010F134 (name is ours)
void Func10F134(SvNpc* npcs, u32 days)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    u32 count = static_cast<s8>(data->unk_0x19764) + days;
    if (count > 127) {
        count = 127;
    }
    const s32 left = static_cast<s8>(data->unk_0x19765);
    data->unk_0x19764 = count;
    if (left > 0) {
        data->unk_0x19765 = static_cast<u32>(left) <= days ? 0 : left - days;
    }
}

// (on Valentine's Day the villager of the other gender with the highest unk_0xB9_1 of the player (a random one of equal
// ones) sends the player a letter with chocolate or roses by the band of the value; returns the villager or -1)
// 0x0010F1E4
u32 Func10F1E4(SvNpc* npcs, SvPlayer* player)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    if (date->month != 2 || time::GetCurrentDate()->day != 14 || player == NULL || !player->playerInfo.IsValid()) {
        return -1;
    }
    SvPersonalId* id = &player->playerInfo;
    s32 best = -1;
    u32 most = 0;
    s32 equal = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc) || GetNpcGender(&npc->npc) == (id->playerData.gender & 1)) {
            continue;
        }
        SvNpcHomeHistory* history = Func30A1C4(npc, id);
        if (history == NULL) {
            continue;
        }
        const u32 value = history->unk_0xB9_1;
        if (static_cast<s32>(most) < static_cast<s32>(value)) {
            equal = 0;
            best = i;
            most = value;
        } else if (most == value) {
            if (Func2FF638(++equal) == 0) {
                best = i;
            }
        }
    }
    if (static_cast<u32>(best) >= 10) {
        return -1;
    }
    const u8 band = GetValueBand(most);
    SvFgName present;
    s32 value;
    switch (band) {
    case 0:
        present = SvFgName(SvFgName::NAME_CHOCOLATE_HEART);
        value = Func2FF638(3);
        break;
    case 1:
        present = SvFgName(SvFgName::NAME_PURPLE_ROSES_2947);
        value = Func2FF638(3) + 3;
        break;
    case 2:
        present = SvFgName(SvFgName::NAME_PINK_ROSES_2945);
        value = Func2FF638(3) + 6;
        break;
    default:
        return -1;
    }
    SvMail mail;
    SvNpc* sender = &npcs[best];
    Func30D044(&mail, sender->npc.villagerId, id, 9, present, value);
    if (!Func30D88C(sender, &mail, id, 3, 0, NULL)) {
        Func30D960(&player->filledWithFF, 8, sender->npc.villagerId, band, 0);
    }
    return best;
}

// (unk_0x19766 becomes the villager, unk_0x19765 -1; bits of the records of all players at the villager are cleared)
// 0x0010F3CC (name is ours)
void Func10F3CC(SvNpc* npcs, s8 index)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    data->unk_0x19765 = -1;
    data->unk_0x19766 = index;
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc == NULL) {
        return;
    }
    ClearNpcStatusUnk2_0(npc);
    for (s32 i = 0; i < 16; i++) {
        SvNpcHomeHistoryFlags* flags = &npc->home[i].flags;
        flags->unk_0x2_1 = 0;
        flags->unk_0x2_2 = 0;
        flags->unk_0x6_1 = 0;
        flags->unk_0x6_3 = 0;
    }
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* history = &npc->home[i];
        if (history->unk_0x0.IsValid()) {
            history->flags.unk_0x6_5 = 0;
        }
    }
}

// (the villagers that live in the town, are not sick and not in the state of Func30E3E0 are paired at random up to three
// times (the partners unk_0x2515/unk_0x2516 are cleared first))
// 0x0010F458
void Func10F458(SvNpc* npcs)
{
    BitSet32 villagers(10, 0);
    const s32 sick = GetSickVillager(npcs, false);
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (Func302050(&npc->npc) && !(npc->status.hasMoved && !npc->status.isBoxed) && !Func30E3E0(npc) &&
            sick != i && !npc->status.isBoxed) {
            villagers.Add(i);
        }
        npc->unk_0x2516 = -1;
        npc->unk_0x2515 = -1;
    }
    if (villagers.count >= 2) {
        PairRandomVillagers(npcs, &villagers, false);
        if (villagers.count >= 2) {
            PairRandomVillagers(npcs, &villagers, true);
            if (villagers.count >= 2) {
                PairRandomVillagers(npcs, &villagers, false);
            }
        }
    }
}

// (on April Fools' Day the villager with a record of the player (unk_0xBC_7) who wakes up first gets the record flag 7;
// on equal times a random one, a personality other than 0 first)
// 0x0010F568
void Func10F568(SvNpc* npcs)
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || !event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY)) {
        return;
    }
    s32 equal = 0;
    u32 bestPersonality = 8;
    SvPersonalId* id = &player->playerInfo;
    s32 best = -1;
    u32 earliest = 0x1900;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (!Func302050(&npc->npc)) {
            continue;
        }
        const SvNpcHomeHistory* history = Func309D90(npc, id);
        if (history == NULL || !history->unk_0xBC_7) {
            continue;
        }
        const u32 personality = Func2FE510(npc);
        // the time the villager wakes up (the night owl ordinance only moves the start of the sleep)
        u32 wake;
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            wake = s_SleepEndsEarlyBird[personality];
        } else {
            GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance();
            wake = s_SleepHours[personality].end;
        }
        if (wake < earliest) {
            earliest = wake;
            best = i;
            equal = 0;
            bestPersonality = Func2FE510(npc);
        } else if (wake == earliest) {
            const u32 other = Func2FE510(npc);
            if (bestPersonality != 0) {
                if (other == 0) {
                    continue;
                }
            } else if (other != 0) {
                best = i;
                equal = 0;
                bestPersonality = other;
            }
            if (Func2FF638(++equal) == 0) {
                best = i;
            }
        }
    }
    NpcNmlRecord* record = Func2FE4A0(best);
    if (record != NULL) {
        SetNpcNmlRecordFlag(record, 7);
    }
}

namespace {
// the first villager whose NpcNml record has the bit of unk_0x44 (-1: none)
DECOMP_ALWAYS_INLINE s32 FindVillagerWithRecordBit(u32 bit)
{
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && IsNpcNmlRecordUnk44Bit(record, bit)) {
            return i;
        }
    }
    return -1;
}

// the slot (0/1) of the birthday list whose record bit (9 + slot) is set, the bit is cleared (-1: none)
DECOMP_ALWAYS_INLINE s32 TakeBirthdaySlot(NpcNmlRecord* record)
{
    for (s32 slot = 0; slot < 2; slot++) {
        if (IsNpcNmlRecordBit(record, 9 + slot)) {
            NpcNmlRecord::Func309828(record, 9 + slot, false);
            return slot;
        }
    }
    return -1;
}

// a villager in the state 3 of unk_0x250F gets the state 2
DECOMP_ALWAYS_INLINE void ResetVillagerState3(SvNpc* npcs, s32 index)
{
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc != NULL && npc->unk_0x250F == 3) {
        npc->unk_0x250F = 2;
    }
}
} // namespace

// 0x0010F678 (name is ours)
void StartVillagerMoveOut(SvNpc* npcs, s32 index, bool isToAnotherTown)
{
    SvNpc* npc = GetValidVillager(npcs, index);
    if (npc == NULL) {
        return;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    if (static_cast<s8>(data->unk_0x19766) == index) {
        data->unk_0x19766 = -1;
        data->unk_0x19764 = 0;
    }
    if (isToAnotherTown) {
        data->isMovingToAnotherTown = 1;
    } else {
        data->isMovingToAnotherTown = 0;
    }
    data->unk_0x19767[0] = index;
    npc->status.isBoxed = 1;
    npc->status.hasMoved = 0;
    npc->status.isBoxed = 1;
    if (isToAnotherTown) {
        Func5B8C58(npc);
    }
    npc->unk_0x250E = 1;
    npc->unk_0x250F = 2;

    NpcNmlRecord* record = Func2FE4A0(index);
    if (record != NULL) {
        record->unk_0x44 = 0;
        record->feeling.Set(0, 0, 0);
    }

    // the partner of the record bits 3/4
    if (FindVillagerWithRecordBit(4) == index) {
        NpcNmlRecord* partner = Func2FE4A0(FindVillagerWithRecordBit(3));
        if (partner != NULL) {
            ClearNpcNmlRecordFlag(partner, 3);
        }
        ResetVillagerState3(npcs, FindVillagerWithRecordBit(3));
    }

    // the other villagers marked for the birthday of this one
    for (s32 i = 0; i < 10; i++) {
        if (i == index) {
            continue;
        }
        NpcNmlRecord* other = Func2FE4A0(i);
        for (s32 slot = 0; slot < 2; slot++) {
            if (!IsNpcNmlRecordBit(other, 9 + slot)) {
                continue;
            }
            if (slot >= 0 && GetBirthdayVillager(slot) == index) {
                NpcNmlRecord::Func309828(other, 9 + slot, false);
                ResetVillagerState3(npcs, i);
            }
            break;
        }
    }

    // its own birthday mark
    const s32 slot = TakeBirthdaySlot(record);
    if (slot >= 0) {
        BitSet32 all;
        all.num = 10;
        all.count = 10;
        all.bits = 0x3FF;
        Func30BF78(npcs, &all, slot);
        Func30C174(npcs, &all, slot);
    }

    Bits64 bits = Func30E90C(npcs, npc, 2, 0, 0, 0);
    if (!IsBit33(bits.bytes, 4)) {
        SvPlayer* player = Func30EBF0(&GetGardenData()->players, &npc->npc);
        if (player != NULL) {
            SvPlayerUnk8DFA* request = &player->unk_0x8DFA;
            if (Func309DC8(request) && FindVillagerIndex(&npc->npc, npcs, 10) == request->unk_0xC) {
                SetBit33(bits.bytes, 4);
            }
        }
    }

    for (u32 kind = 0; kind < 33; kind++) {
        if (!IsBit33(bits.bytes, kind)) {
            continue;
        }
        switch (kind) {
        case 1:
            Func30ECEC(npcs, index, 0);
            break;
        case 2:
            Func30ECEC(npcs, index, 1);
            break;
        case 4:
            Func30ECEC(npcs, index, 3);
            break;
        case 5:
            Func30ECEC(npcs, index, 4);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            SvPlayerData* players = &GetGardenData()->players;
            for (s32 p = 0; p < 4; p++) {
                SvPlayer* player = players->Get(static_cast<u8>(p));
                if (player == NULL || !player->playerInfo.IsValid()) {
                    continue;
                }
                SvPlayerUnk8D84* entry = &player->unk_0x8D84;
                if (!entry->unk_0x6C.IsEmpty() && !Func758A18(entry) && Func758790(entry, &npc->npc)) {
                    Func5BEB3C(entry, player);
                }
            }
            break;
        }
        case 13: {
            SvNpcDataUnk1764E* entry = &data->unk_0x1764E;
            const s32 villager = data->unk_0x1764E.villager;
            if (villager != -1 && villager == index) {
                Func5BC914(entry);
                Func5BC9B0(entry);
                Func30C5E4(entry);
            }
            break;
        }
        case 14:
        case 15:
            if (!Func3097CC(&data->unk_0x173A4)) {
                Func30B944(&data->unk_0x173A4, 0);
            }
            break;
        case 16:
        case 17:
            if (!Func3097CC(&data->unk_0x173CA)) {
                Func30B944(&data->unk_0x173CA, 0);
            }
            break;
        case 18:
            if (Func757CA0(&data->unk_0x173F0)) {
                BsTimeBelWindow::CancelHideAndSeek();
                ClearNpcDataUnk173F0(&data->unk_0x173F0);
            }
            break;
        case 19:
            data->sickness.Reset(time::GetCurrentDate());
            break;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            Func30ECEC(npcs, index, 11);
            break;
        }
    }
}

namespace {
// (inline) the years of the birthday letters that a villager sent to the players (SvNpc::birthdayLetterYears)
DECOMP_ALWAYS_INLINE u16* GetLetterYears(SvNpc* npc)
{
    return npc->birthdayLetterYears;
}
} // namespace

// 0x0010FF58 (name is ours)
void SendVillagerBirthdayLetters(SvNpc* npcs)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    const s32 movingA = static_cast<s8>(data->unk_0x19767[0]);
    const s32 movingB = static_cast<s8>(data->unk_0x19766);
    SvNpc* npc = npcs;
    for (s32 i = 0; i < 10; i++, npc++) {
        if (i == movingB || i == movingA || !Func302050(&npc->npc)) {
            continue;
        }
        if (npc->status.hasMoved && !npc->status.isBoxed) {
            continue;
        }
        if (Func30E3E0(npc) || npc->status.hasMoved || npc->status.isBoxed) {
            continue;
        }
        const s32 year = GetNpcBirthdayYear(npc, 7, 0, date);
        if (year == -1) {
            continue;
        }
        SvPlayerData* players = &GetGardenData()->players;
        for (s32 p = 0; p < 4; p++) {
            SvPlayer* player = players->Get(static_cast<u8>(p));
            if (player == NULL) {
                continue;
            }
            SvPersonalId* personalId = &player->playerInfo;
            if (!personalId->IsValid()) {
                continue;
            }
            SvNpcHomeHistory* record = Func30A1C4(npc, personalId);
            if (record == NULL || !record->flags.unk_0x6_7) {
                continue;
            }
            if (!player->playerFlags.finishedFirstDay || player->unk_0x8F28 == 0) {
                continue;
            }
            if (record->flags.unk_0x5_1 && GetLetterYears(npc)[static_cast<u8>(p)] == year) {
                continue;
            }
            SvMail mail;
            sead::FixedSafeString<32> file;
            file.format("Mail_%s_Npcbday", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
            SvFgName paper = Func30DE0C(Func2FE510(npc));
            // (TODO(merge): the method of the delegate is copied from 0x0088FC90, see g_NpcPhraseDelegate)
            g_NpcPhraseDelegate.mObject = npc;
            const s32 label = Func2FF638(3) + 1;
            Func30DFEC(&mail, file.getCString(), label, npc, personalId, &paper, &g_NpcPhraseDelegate);
            u32 kind = 3;
            if (FindBirthdayVillager(i) >= 0) {
                kind = 0;
            }
            if (Func30D88C(npc, &mail, personalId, kind, 1, NULL)) {
                GetLetterYears(npc)[static_cast<u8>(p)] = year;
                record->flags.unk_0x5_1 = 1;
            }
        }
    }
}
