#include "Sv/dSvNpcMove.h"
#include "Other/dTicketList.h"
#include "Npc/npc_Extern.h"
#include "Sv/dSvNpcRequests.h"

#include "Ac/dAcNpcNmlExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Other/dRegion.h"
#include "event/dEventBase.h"
#include "event/event_Extern.h"
#include "script/dPhrase.h"
#include "script/dWordNumDigit.h"
#include "field/field_Extern.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "script/dStrCommonLabel.h"
#include "script/dStrMgr.h"
#include "script/dWordPtrSv.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Bs/dBsSvDemo.h"
#include "Sv/dSvHouse.h"
#include "sead/seadCheckedArray.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dFriendList.h"
#include "Sound/sound_Extern.h"
#include "event/event_Api.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Sv/dSvNpcDay.h"
#include "sead/seadFixedSafeString.h"
#include "Other/dMailLoadAdapt.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "stage/stage_Api.h"
#include "script/dItemFilters.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvHolder.h"
#include "Bs/dBsNpcMgr.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "field/dFieldBuilderUtil.h"
#include "sead/seadRandom.h"
#include "Other/dTourData.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvNpcGifts2.h"
#include "Other/dHelpers31.h"
#include <cstring>

// The Thumb part of the daily functions of the villagers (Sv/dSvNpcMove.h; all names are ours unless noted).

namespace {
// the villagers of a town
const u32 VILLAGER_NUM = 10;
// the records of the players at a villager
const u32 HOME_HISTORY_NUM = 0x10;
// the letters of a villager
const u32 NPC_LETTER_NUM = 5;
// the default of the years birthdayLetterYears of a villager
const u16 NPC_DEFAULT_YEAR = 2011;
// the items of the shop of the Able Sisters (five items, then the items of the eight displays)
const u32 ABLE_DISPLAY_SLOT = 5;
const u32 ABLE_DISPLAY_NUM = 8;
const u32 ABLE_SLOT_NUM = ABLE_DISPLAY_SLOT + ABLE_DISPLAY_NUM;

// (inline, like BitSet32::Add/Remove) a place of the set is set / cleared
DECOMP_ALWAYS_INLINE void AddBit(BitSet32* set, u32 index)
{
    if (index < set->num && !(set->bits & (1 << index))) {
        set->bits |= 1 << index;
        set->count++;
    }
}
DECOMP_ALWAYS_INLINE void RemoveBit(BitSet32* set, u32 index)
{
    if (index < set->num && (set->bits & (1 << index))) {
        set->bits &= ~(1 << index);
        set->count--;
    }
}

// (inline) the villager of the index (NULL: out of range)
DECOMP_ALWAYS_INLINE SvNpc* GetVillagerAt(SvNpc* npcs, u32 index)
{
    return index < VILLAGER_NUM ? &npcs[index] : NULL;
}

// the villager ids (the entries of the villager table) and the personalities (Func2FE510)
const u32 VILLAGER_ID_NUM = 399;
const u32 PERSONALITY_NUM = 8;
// the personalities 3 and 7, which AddNewVillagers does not prefer
const u32 EXCLUDED_PERSONALITIES = 0x88;

// (inline, like BitSet32::SetBits) the bits are set and counted again
DECOMP_ALWAYS_INLINE void SetBitsInline(BitSet32* set, u32 bits)
{
    set->count = 0;
    set->bits = bits;
    for (s32 i = 0; i < static_cast<s32>(set->num); i++) {
        if (bits & 1) {
            set->count++;
        }
        bits >>= 1;
    }
}

// (inline) the move state of a villager (status bits 9..10)
DECOMP_ALWAYS_INLINE u32 GetMoveState(const SvNpc* npc)
{
    return npc->status.unk_0x1_1;
}

// (inline) the first villager slot that is free (no valid villager or, with isState6, one with unk_0x2508 6)
DECOMP_ALWAYS_INLINE SvNpc* FindFreeVillagerSlot(SvNpc* npcs, bool isState6)
{
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = &npcs[i];
        if (!Func302050(&npc->npc) || (isState6 && npc->unk_0x2508 == 6)) {
            return GetVillagerAt(npcs, i);
        }
    }
    return NULL;
}

// (inline) the villagers of the save data
DECOMP_ALWAYS_INLINE SvNpc* GetTownVillagers()
{
    return GetGardenPlus()->data.npcData.npcs;
}

// (inline) the years of the players (SvNpc::birthdayLetterYears)
DECOMP_ALWAYS_INLINE u16* GetNpcYears(SvNpc* npc)
{
    return npc->birthdayLetterYears;
}

// (inline, like Func1141BC) the band 0..5 of a value by the six limits of the table 0x0088FC68
DECOMP_ALWAYS_INLINE u8 GetValueBand(u32 value)
{
    for (s32 i = 0; i < 6; i++) {
        if (g_Unknown88FC68[i] <= value) {
            return static_cast<u8>(i);
        }
    }
    return 5;
}

// (inline) the villager is the object of the phrase delegate
DECOMP_ALWAYS_INLINE void SetNpcPhraseDelegate(SvNpc* npc)
{
    g_NpcPhraseDelegate.mObject = npc;
    // TODO(merge): g_NpcPhraseDelegate.mMethod = &SvNpc::SetBirthdayWords (0x00113704 is a member function of
    // svnpc::Animal = SvNpc after the RTTI of the delegate; the original copies the PMF from 0x0088FC90)
}

// a villager of SendNpcBirthdayLetters with its value
struct BirthdayPick {
    s32 index;
    s32 value;
};
} // namespace

// ---- the villagers of the town ----

// 0x00110218 (name is ours)
void MarkTopVillagersOfYear(SvNpc* npcs)
{
    SvPlayer* player = Func3091F0(Func3091E4());
    const s32 hour = time::GetCurrentDate()->hour;
    SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(SvGetPlayerSaveNo());
    house = Func7172B0(house);
    if (player == NULL || !player->playerFlags.unk_0x12_1 || Func726180(house) == 0 || hour < 6 || hour > 23 ||
        time::GetCurrentDate()->year == player->unk_0x8F2A) {
        return;
    }

    const s32 sick = GetSickVillager(npcs, false);
    sead::CheckedArray<s32, VILLAGER_NUM> values;
    BitSet32 candidates;
    candidates.num = VILLAGER_NUM;
    candidates.bits = 0;
    candidates.count = 0;
    BitSet32 birthdays;
    birthdays.num = VILLAGER_NUM;
    birthdays.bits = 0;
    birthdays.count = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (!Func302050(&npc->npc)) {
            continue;
        }
        const SvNpcHomeHistory* record = Func309D90(npc, &player->playerInfo);
        if (record == NULL || sick == i || npc->status.isBoxed || npc->status.hasMoved) {
            continue;
        }
        values[i] = record->unk_0xB9_1;
        AddBit(&candidates, i);
        if (FindBirthdayVillager(i) >= 0) {
            AddBit(&birthdays, i);
        }
    }
    if (candidates.count < 3) {
        return;
    }

    s32 picks[3] = {-1, -1, -1};
    for (s32 k = 0; k < 3; k++) {
        s32 max = 0;
        u32 ties = 0;
        for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
            if (!(static_cast<u32>(i) < candidates.num && (candidates.bits & (1 << i)))) {
                continue;
            }
            // the first one has no birthday today
            if (k == 0 && static_cast<u32>(i) < birthdays.num && (birthdays.bits & (1 << i))) {
                continue;
            }
            if (values[i] > max) {
                picks[k] = i;
                max = values[i];
                ties = 0;
            } else if (values[i] == max) {
                ties++;
                if (Func2FF638(ties) == 0) {
                    picks[k] = i;
                }
            }
        }
        if (picks[k] < 0) {
            return;
        }
        RemoveBit(&candidates, picks[k]);
    }

    NpcNmlRecord* first = Func2FE4A0(picks[0]);
    if (first == NULL) {
        return;
    }
    SetNpcNmlRecordFlag(first, 5);
    NpcNmlRecord* second = Func2FE4A0(picks[1]);
    if (second == NULL) {
        ClearNpcNmlRecordFlag(first, 5);
        return;
    }
    SetNpcNmlRecordFlag(second, 6);
    NpcNmlRecord* third = Func2FE4A0(picks[2]);
    if (third == NULL) {
        ClearNpcNmlRecordFlag(first, 5);
        ClearNpcNmlRecordFlag(second, 6);
        return;
    }
    SetNpcNmlRecordFlag(third, 6);
}

// 0x00110448 (name is ours)
void Func110448(SvNpc* npcs)
{
    s32 pick = -1;
    const SvNpcData* data = SvNpcData::FromNpcs(npcs);
    const s32 excluded2 = static_cast<s8>(data->unk_0x19769);
    const s32 excluded1 = static_cast<s8>(data->unk_0x19767[1]);
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func30A5AC(&date, 7, 0, 0, 0);
    BitSet32 preferred;
    preferred.num = VILLAGER_NUM;
    preferred.bits = 0;
    preferred.count = 0;
    BitSet32 candidates;
    candidates.num = VILLAGER_NUM;
    candidates.bits = 0;
    candidates.count = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (i == excluded1 || i == excluded2 || !Func302050(&npc->npc)) {
            continue;
        }
        if (npc->status.hasMoved && !npc->status.isBoxed) {
            continue;
        }
        if (Func30E3E0(npc)) {
            continue;
        }
        Bits64 bits = Func30E90C(npcs, npc, 2, 0, 0, 1);
        if (CountBits33(bits.bytes, 1) != 0) {
            continue;
        }
        if (GetNpcBirthdayYear(npc, 7, 0, &date) != -1) {
            continue;
        }
        AddBit(&candidates, i);
        if (npc->unk_0x2508 != 4 && npc->unk_0x2508 != 5) {
            AddBit(&preferred, i);
        }
    }
    if (preferred.count != 0) {
        pick = preferred.PickRandom();
    } else if (candidates.count != 0) {
        pick = candidates.PickRandom();
    }
    Func10F3CC(npcs, pick);
}

// 0x00110580 (name is ours)
void Func110580(SvNpc* npcs, BitSet32* villagers)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    const s32 index = static_cast<s8>(data->unk_0x1744C.unk_0x200);
    if (index != -1) {
        NpcNmlRecord* record = Func2FE4A0(index);
        if (record != NULL) {
            record->unk_0x24 = 3;
        }
    }

    if (event::Func308E74() == event::EVENT_ID_NONE && FriendList::s_pInstance->m_FriendNum != 0) {
        SvPlayer* player = Func3091F0(Func3091E4());
        if (player != NULL && !Func309DC8(&player->unk_0x8E08)) {
            SvPlayerData* players = &GetGardenPlus()->data.players;
            bool hasBit6 = false;
            bool hasBit7 = false;
            for (s32 i = 0; i < 4; i++) {
                SvPlayer* other = Func302030(players, static_cast<u8>(i));
                if (other != NULL) {
                    if (other->playerFlags.unk_0xC_6) {
                        hasBit6 = true;
                    }
                    if (other->playerFlags.unk_0xC_7) {
                        hasBit7 = true;
                    }
                }
            }
            if ((hasBit6 & hasBit7) && Func2FF638(100) < 20) {
                AssignRandomVillagerState(villagers, 20);
            }
        }
    }

    if (event::Func308E74() == event::EVENT_ID_NONE && Func30BA74() == event::EVENT_ID_NONE &&
        !Func309DC8(&data->unk_0x173F0.unk_0x46) && Func2FF638(100) < 25) {
        AssignRandomVillagerState(villagers, 18);
    }
}

// 0x00110668 (name is ours)
void SendNpcBirthdayLetters(SvNpc* npcs, bool isClearSent)
{
    if (isClearSent) {
        SvNpc* npc = npcs;
        for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
            if (!Func302050(&npc->npc)) {
                continue;
            }
            for (u32 j = 0; j < HOME_HISTORY_NUM; j++) {
                SvNpcHomeHistory* history = j < HOME_HISTORY_NUM ? &npc->home[j] : NULL;
                if (history != NULL) {
                    history->flags.unk_0x7_3 = 0;
                }
            }
        }
    }

    SvPlayerData* players = &GetGardenPlus()->data.players;
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    for (s32 p = 0; p < 4; p++) {
        if (SvNpcData::FromNpcs(npcs)->unk_0x196F6[static_cast<u8>(p)] == date.year) {
            continue;
        }
        bool isSent = false;
        SvPlayer* player = Func302030(players, static_cast<u8>(p));
        if (player == NULL || !IsPlayerBirthday(player, &date)) {
            continue;
        }

        // the two villagers with the highest value unk_0x3_1 (ties: by chance)
        BirthdayPick picks[2] = {{10, 0}, {10, 0}};
        s32 num = 0;
        SvPersonalId* personalId = &player->playerInfo;
        for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
            SvNpc* npc = &npcs[i];
            if (!Func302050(&npc->npc)) {
                continue;
            }
            SvPlayer* birthdayPlayer = player;
            if (birthdayPlayer == NULL) {
                birthdayPlayer = Func3091F0(Func3091E4());
                if (birthdayPlayer == NULL) {
                    continue;
                }
            }
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            if (!IsPlayerBirthday(birthdayPlayer, now) || now->hour < 6) {
                continue;
            }
            const SvNpcHomeHistory* record = Func309D90(npc, &birthdayPlayer->playerInfo);
            if (record == NULL || !record->flags.unk_0x6_7 || record->flags.unk_0x5_2 ||
                GetValueBand(record->flags.unk_0x3_1) > 3) {
                continue;
            }
            SvNpc* townNpcs = GetTownVillagers();
            const s32 index = FindVillagerIndex(&npc->npc, townNpcs, VILLAGER_NUM);
            if (index < 0 || Func2FE4A0(index) == NULL || record->flags.unk_0x8_1 || record->flags.unk_0x8_2) {
                continue;
            }
            if (FindBirthdayVillager(index) >= 0 || npc->status.isBoxed || GetSickVillager(townNpcs, false) == index) {
                continue;
            }
            NpcNmlRecord* nmlRecord = Func2FE4A0(i);
            if (nmlRecord == NULL || IsNpcNmlRecordUnk44Bit(nmlRecord, 5) || IsNpcNmlRecordUnk44Bit(nmlRecord, 6)) {
                continue;
            }
            const SvNpcHomeHistory* history = Func30A1C4(npc, personalId);
            if (history == NULL) {
                continue;
            }
            const s32 value = history->flags.unk_0x3_1;
            if (GetValueBand(value) > 2) {
                continue;
            }
            if (num == 0) {
                picks[0].index = i;
                picks[0].value = value;
                num = 1;
            } else if (num == 1) {
                s32 slot = 1;
                if (picks[0].value < value || (picks[0].value == value && Func2FF638(2) == 0)) {
                    picks[1] = picks[0];
                    slot = 0;
                }
                picks[slot].index = i;
                picks[slot].value = value;
                num = 2;
            } else if (picks[0].value < value || (picks[0].value == value && Func2FF638(2) == 0)) {
                picks[1] = picks[0];
                picks[0].index = i;
                picks[0].value = value;
            } else if (picks[1].value < value || (picks[1].value == value && Func2FF638(2) == 0)) {
                picks[1].index = i;
                picks[1].value = value;
            }
        }

        for (s32 k = 0; k < num; k++) {
            SvNpc* npc = GetVillagerAt(npcs, picks[k].index);
            if (npc == NULL || !Func2FE4C0(npc)) {
                continue;
            }
            SvMail mail;
            sead::FixedSafeString<32> file;
            file.format("Mail_%s_Bday", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
            SvFgName paper = Func30DE0C(Func2FE510(npc));
            // (the callback is set but not passed; TODO(merge): its method is SvNpc::SetBirthdayWords, see
            // g_NpcPhraseDelegate)
            SetNpcPhraseDelegate(npc);
            const s32 label = Func2FF638(3) + 1;
            Func30DFEC(&mail, file.getCString(), label, npc, personalId, &paper, NULL);
            mail.Func769154(PickVillagerGift(1, NULL, 0), 1);
            if (Func30D88C(npc, &mail, personalId, 5, 1, NULL)) {
                SvNpcHomeHistory* sent = Func30A1C4(npc, personalId);
                if (sent != NULL) {
                    sent->flags.unk_0x7_3 = 1;
                }
                isSent = true;
            }
        }
        if (isSent) {
            Func5B7F10(npcs, static_cast<u8>(p), date.year);
        }
    }
}

// 0x00110A7C (name is ours)
void Func110A7C(SvNpc* npcs)
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || player->unk_0x8F77.unk_0x1_0 || !player->playerFlags.finishedFirstDay) {
        return;
    }
    if (event::HasActiveEvent(true) || event::IsActive(36)) {
        return;
    }
    if (event::IsActive(35) && static_cast<u32>(Func30FCCC()) < 10) {
        return;
    }
    if (Func2FF638(100) >= 10) {
        return;
    }

    // the villagers with a partner (unk_0x2515)
    BitSet32 villagers;
    villagers.num = VILLAGER_NUM;
    villagers.bits = 0;
    villagers.count = 0;
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        NpcNmlRecord* record = Func2FE4A0(i);
        if (!Func302050(&npc->npc) || npc->status.isBoxed || npc->status.hasMoved) {
            continue;
        }
        Bits64 bits = Func30E90C(npcs, npc, 0, 1, 0, 0);
        if (CountBits33(bits.bytes, 1) != 0) {
            continue;
        }
        if (record == NULL || record->unk_0x44 != 0 || Func309B70(npc, NULL) || npc->unk_0x2515 == -1) {
            continue;
        }
        AddBit(&villagers, i);
    }
    const s32 sick = GetSickVillager(npcs, false);
    if (static_cast<u32>(sick) < VILLAGER_NUM) {
        RemoveBit(&villagers, sick);
    }
    if (villagers.count < 2) {
        return;
    }

    // a random pair of a villager and its partner (both in the set)
    bool isFound = false;
    s32 first = -1;
    s32 second = -1;
    npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (!(static_cast<u32>(i) < villagers.num && (villagers.bits & (1 << i)))) {
            continue;
        }
        if (isFound && Func2FF638(100) >= 50) {
            continue;
        }
        if (Func2FF638(100) < 50) {
            first = i;
            second = npc->unk_0x2515;
        } else {
            second = i;
            first = npc->unk_0x2515;
        }
        if (static_cast<u32>(first) < villagers.num && (villagers.bits & (1 << first)) &&
            static_cast<u32>(second) < villagers.num && (villagers.bits & (1 << second))) {
            villagers.bits &= ~(1 << first);
            if (villagers.bits & (1 << second)) {
                villagers.bits &= ~(1 << second);
            }
            if (isFound) {
                break;
            }
            isFound = true;
        } else {
            RemoveBit(&villagers, first);
            RemoveBit(&villagers, second);
            first = -1;
            second = -1;
        }
    }
    if (first == -1 || second == -1) {
        return;
    }

    SvNpc* firstNpc = GetVillagerAt(npcs, first);
    if (firstNpc == NULL || !Func2FE4C0(firstNpc)) {
        firstNpc = NULL;
    }
    SvNpc* secondNpc = GetVillagerAt(npcs, second);
    if (secondNpc == NULL || !Func2FE4C0(secondNpc)) {
        secondNpc = NULL;
    }
    NpcNmlRecord* firstRecord = Func2FE4A0(first);
    NpcNmlRecord* secondRecord = Func2FE4A0(second);
    if (firstNpc == NULL || secondNpc == NULL || firstRecord == NULL || secondRecord == NULL) {
        return;
    }
    firstNpc->unk_0x250F = 2;
    secondNpc->unk_0x250F = 3;
    SetNpcNmlRecordFlag(firstRecord, 4);
    SetNpcNmlRecordFlag(secondRecord, 3);
}

// 0x00110CFC (name is ours)
void UpdateNpcDailyStates(SvNpc* npcs, s32 days)
{
    ClearNpcTopics(true);
    SvNpcData::FromNpcs(npcs)->unk_0x1744C.unk_0x200 = 0xFF;
    if (event::IsActive(2) || event::IsActive(36)) {
        return;
    }
    BitSet32 villagers = Func310334(npcs);
    if (days != 0) {
        RollSickness(npcs, &villagers, days);
        // a free unit in the town (an empty item, not HasPart95E93E or IsAttribute02_03_04_A2_A5_F8)
        bool hasFreeUnit = false;
        Field* field = stage::GetField(FIELD_NAME_TOWN);
        if (field != NULL) {
            for (s32 z = 16; z < 80; z++) {
                for (s32 x = 16; x < 96; x++) {
                    const SvFgName* item = field->GetFg(x, z, 0);
                    if (item != NULL && !FdInfo::HasPart95E93E(x, z, FIELD_NAME_TOWN) &&
                        !FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_TOWN) && item->IsEmpty()) {
                        hasFreeUnit = true;
                        goto found;
                    }
                }
            }
        }
    found:
        Func10E694(npcs, &villagers, hasFreeUnit);
        Func10CBD0(npcs, &villagers, hasFreeUnit);
    }
    Func110580(npcs, &villagers);
    Func3104EC(npcs, &villagers);
    Func31055C();
}

// 0x00110DD4 (name is ours)
void Func110DD4(SvNpc* npcs)
{
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL) {
        return;
    }
    SvPersonalId* personalId = &player->playerInfo;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = &npcs[i];
        if (!Func302050(&npc->npc)) {
            continue;
        }
        SvNpcHomeHistory* history = Func30A1C4(npc, personalId);
        if (history == NULL || !history->unk_0x0.IsValid() || !history->flags.unk_0x4_7) {
            continue;
        }
        history->flags.unk_0x4_7 = 0;
        history->flags.unk_0x0_7 = 1;
    }
}

// 0x00110E38 (name is ours)
void Func110E38(SvNpc* npcs, BitSet32* candidates, BitSet32* chosen, s32* left)
{
    const s32 special = Func30FCCC();
    SvNpc* npc = npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++, npc++) {
        if (!Func302050(&npc->npc)) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL) {
            const u32 old = record->unk_0x44;
            record->unk_0x44 = 0;
            if (i == special) {
                record->unk_0x44 = 0x20;
            }
            if ((old >> 6) & 1) {
                record->unk_0x44 |= 0x40;
            }
        }
        if (i == special) {
            (*left)--;
            npc->unk_0x250E = 0;
            continue;
        }

        // 0: a candidate that is chosen, 1: none, 2: a candidate
        s32 state;
        if (!Func302050(&npc->npc)) {
            state = 2;
            goto add;
        }
        {
            SvNpc* townNpcs = GetTownVillagers();
            const s32 index = FindVillagerIndex(&npc->npc, townNpcs, VILLAGER_NUM);
            if (FindBirthdayVillager(index) >= 0 && Func309A14(npc)) {
                state = 1;
                goto set;
            }
            if (npc->status.isBoxed || npc->status.hasMoved) {
                state = 1;
                goto set;
            }
            SvPlayer* current = SvGetCurrentPlayer();
            if (current != NULL) {
                SvPlayerUnk8DFA* request = &current->unk_0x8DFA;
                if (Func3097A8(request)) {
                    if (request->unk_0xC == index) {
                        state = 0;
                        goto add;
                    }
                    if (request->villager == index) {
                        state = 1;
                        goto set;
                    }
                }
            }
            SvNpcDataUnk173A4* data = NULL;
            switch (Func30B848(townNpcs, &npc->npc)) {
            case 14:
            case 15:
                data = &SvNpcData::FromNpcs(townNpcs)->unk_0x173A4;
                break;
            case 16:
            case 17:
                data = &SvNpcData::FromNpcs(townNpcs)->unk_0x173CA;
                break;
            }
            if (data != NULL) {
                state = 0;
                goto add;
            }
            if (GetSickVillager(townNpcs, false) == index) {
                state = 1;
                goto set;
            }
            state = 2;
            SvPlayer* player = Func3091F0(Func3091E4());
            if (player != NULL) {
                townNpcs = GetTownVillagers();
                const s32 townIndex = FindVillagerIndex(&npc->npc, townNpcs, VILLAGER_NUM);
                const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
                if (history != NULL) {
                    const bool isSelected = static_cast<s8>(SvNpcData::FromNpcs(townNpcs)->unk_0x19766) == townIndex;
                    if (isSelected) {
                        if (!history->flags.unk_0x2_1) {
                            state = 0;
                        }
                    } else if (history->flags.unk_0x2_1 && !history->flags.unk_0x6_1 && !history->flags.unk_0x6_3) {
                        state = 0;
                    }
                }
            }
        }
    add:
        AddBit(candidates, i);
        npc->unk_0x250E = 1;
        if (state == 0) {
            AddBit(chosen, i);
        }
        continue;
    set:
        npc->unk_0x250E = state;
    }
}

// 0x00111064 (name is ours)
void Func111064(SvNpc* npcs)
{
    if (event::IsActive(2) || event::IsActive(36)) {
        return;
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date = *Func51E368();
    time::AddHours(&date, 1);
    if (!Func2FB6DC(*now, date)) {
        return;
    }
    ClearNpcTopics(false);
    BitSet32 villagers = Func310334(npcs);
    // only the villagers without a topic
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        if (!(static_cast<u32>(i) < villagers.num && (villagers.bits & (1 << i)))) {
            continue;
        }
        NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && record->unk_0x24 == 33) {
            continue;
        }
        RemoveBit(&villagers, i);
    }
    Func3104EC(npcs, &villagers);
    Func31055C();
}

// 0x00111114 (name is ours)
bool Func111114(SvNpc* npcs, s32* outIndex, SvFgName* outItem)
{
    *outIndex = -1;
    *outItem = SvFgName::s_Empty;

    // a random villager (not moved or boxed, not sick)
    BitSet32 villagers;
    villagers.num = VILLAGER_NUM;
    villagers.bits = 0;
    villagers.count = 0;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = &npcs[i];
        if (Func302050(&npc->npc) && !npc->status.hasMoved && !npc->status.isBoxed) {
            AddBit(&villagers, i);
        }
    }
    const s32 sick = GetSickVillager(npcs, false);
    if (sick != -1) {
        RemoveBit(&villagers, sick);
    }
    if (villagers.count == 0) {
        return false;
    }
    *outIndex = villagers.PickRandom();
    SvNpc* npc = GetVillagerAt(npcs, *outIndex);
    if (npc == NULL || !Func2FE4C0(npc)) {
        *outIndex = -1;
        return false;
    }

    // the furniture slots of the villager that may be given away (0..9, 14 = 10, 15 = 11, the four of Func31082C = 12..15)
    BitSet32 slots;
    slots.num = 16;
    slots.bits = 0;
    slots.count = 0;
    s32 num = 0;
    SvFgName item;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    for (s32 i = 0; i < 10; i++) {
        item = Func30B5A8(npc, i);
        if (!Func30B658(&item)) {
            continue;
        }
        num++;
        if (Func310588(entry, i) || !Func3105F8(&item, 0) || Func3107F4(&item) || Func3054B8(&item) >= 3) {
            continue;
        }
        AddBit(&slots, i);
    }
    item = GetNpcFurniture14(npc);
    if (Func30B658(&item)) {
        num++;

        if ((entry == NULL || !entry->unk21_7) && Func3105F8(&item, 0) && !Func3107F4(&item)) {
            AddBit(&slots, 10);
        }
    }
    item = GetNpcFurniture15(npc);
    if (Func30B658(&item)) {
        num++;
        // (the bit of Func112798)
        if ((entry == NULL || !entry->unk21_6) && Func3105F8(&item, 0) && !Func3107F4(&item)) {
            AddBit(&slots, 11);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        item = Func31082C(npc, i);
        if (!Func30B658(&item)) {
            continue;
        }
        num++;
        if (Func3105F8(&item, 0) && !Func3107F4(&item)) {
            AddBit(&slots, 12 + i);
        }
    }

    const u32 personality = Func2FE510(npc);
    s32 slot;
    if (personality == 3 || personality == 4 || personality == 6 || personality == 7) {
        if (num < 6) {
            goto other;
        }
        slot = slots.PickRandom();
        if (slot < 0) {
            goto other;
        }
    } else {
        if (Func2FF638(100) < 5) {
            goto group;
        }
        if (num >= 8) {
            slot = slots.PickRandom();
            if (slot >= 0) {
                goto give;
            }
        }
        if (Func2FF638(100) < 30) {
            goto group;
        }
        goto other;
    }
give:
    // the item of the slot is given away
    *outItem = Func310880(npc, slot);
    Func112D48(npc, slot, &SvFgName::s_Empty, 0);
    return true;

group:
    {
        // a random item of the group 138
        SvFgNameSet set;
        SetupFgNameSet(&set, 138);
        *outItem = PickFgName(&set);
        return true;
    }

other:
    {
        // a random item of the kind 5 that the villager does not have
        SvFgNameSet set;
        set.AddOfKind(5, 5, false);
        for (s32 i = 0; i < 10; i++) {
            item = Func30B5A8(npc, i);
            if (Func30B658(&item)) {
                RemoveFgName(&set, &item);
            }
        }
        for (s32 i = 0; i < 4; i++) {
            item = Func31082C(npc, i);
            if (Func30B658(&item)) {
                RemoveFgName(&set, &item);
            }
        }
        item = GetNpcFurniture14(npc);
        if (Func30B658(&item)) {
            RemoveFgName(&set, &item);
        }
        item = GetNpcFurniture15(npc);
        if (Func30B658(&item)) {
            RemoveFgName(&set, &item);
        }
        for (u32 i = 0; i < 4; i++) {
            const SvFgName* group1 = i < 4 ? &npc->unk_0x8C6[i] : NULL;
            if (group1 != NULL && Func30B658(group1)) {
                RemoveFgName(&set, group1);
            }
        }
        *outItem = PickFgName(&set);
        return !outItem->IsEmpty();
    }
}

// 0x00111F60 (name is ours)
bool IsVillagerBitSet(u16 id, const u8* bits)
{
    if (bits == NULL || id >= 399) {
        return false;
    }
    const u32 byte = id >> 3;
    if (byte >= 50) {
        return false;
    }
    return (bits[byte] >> (id & 7)) & 1;
}

// (the four tests of the shops that villagers may visit: the states 6 cafe, 8 Nooklings, 21 Able Sisters and 5 Re-Tail
// of BsNpcMgr; like the tests in dSvNpcDayThumb.cpp)
// 0x00111FA8
bool Func111FA8()
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    if (!IsStructurePlaced(STRUCTURE_CAFE)) {
        return false;
    }
    if (event::Func308E74() != event::EVENT_ID_NONE) {
        return false;
    }
    SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
    if (host == NULL || !host->playerFlags.finishedFirstDay) {
        return false;
    }
    return !Func3094C0(&GetGardenPlus()->data.townData.unk_0x1DABC, time::GetCurrentDate());
}

// 0x00112004
bool Func112004()
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    if (shop == NULL || !Func7123A8(shop) || !Func711BEC(shop)) {
        return false;
    }
    switch (shop->nooklingState) {
    case 1:
    case 2:
    case 3:
    case 4:
        return true;
    default:
        return false;
    }
}

// 0x00112044 (name is ours)
bool Func112044()
{
    SvNpcData* data = &GetGardenPlus()->data.npcData;
    const SvNpcRef* camper = &data->unk_0x1767A.unk_0x0;
    if (!Func302050(camper)) {
        return false;
    }
    if (data->unk_0x1976A == 1) {
        return time::GetCurrentDate()->hour < 17;
    }
    if (Func302050(camper) && data->unk_0x172F4_4 && data->unk_0x1976A != 0) {
        return false;
    }
    return time::GetCurrentDate()->hour >= 9;
}

// 0x001120B8
bool Func1120B8()
{
    const SvAbleSistersShop* able = &GetGardenPlus()->data.townData.shops.ableSisters;
    const SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
    return able != NULL && Func713E34(able) && Func713C34(able) && host != NULL && host->playerFlags.unk_0xF_6;
}

// 0x00112104
bool Func112104()
{
    if (netgame::IsMultiPlayer() || event::Func308E74() != event::EVENT_ID_NONE) {
        return false;
    }
    const SvPlayer* host = SvGetNetPlayer(netgame::PLAYER_NO_0);
    if (host == NULL || !host->playerFlags.finishedFirstDay || !host->playerFlags.unk_0x4_1) {
        return false;
    }
    // (the original tests the address of the Re-Tail shop against NULL and passes it to both tests)
    if (!Func30929C() || !Func309378()) {
        return false;
    }
    return GetGardenPlus()->data.townData.shops.campground.campingCars[1] != NPC_ID_SP_FIRST + 2;
}

// (the items of the room of the villager in its hut of the tour) the first ten items of the room layout give the places
// and orientations (ids 0x6000..0x6003) of the ten furniture items of the villager entry; usual furniture (not the kinds
// 36, 39, 40, no parameter kind) is put rotated into layer 0; on the level 0 of the tour they are taken out at random
// until at most five are left; the items left are remembered for the hut. The original returns false (an unknown
// villager or place id) or true.
// 0x00112300 (name is ours)
bool Func112300(const FgDataItem* items, SvFgBlock* layer0, SvFgBlock* layer1, sead::Random* random, u16 villager,
                u32 hut, bool isLevel0)
{
    (void)layer1;
    const UnknownA8449CEntry* entry = GetVillagerTableEntry(&g_UnknownA8449C, villager);
    if (entry == NULL) {
        return false;
    }
    const SvFgName* furniture = reinterpret_cast<const SvFgName*>(entry->furniture);
    SvFgName item;
    SvFgName rotated;
    SvFgName placed[10];
    BitSet32 set;
    set.num = 10;
    set.bits = 0;
    set.count = 0;
    for (u32 i = 0; i < 10; i++) {
        placed[i] = SvFgName::s_Empty;
        u32 orientation;
        switch (items[i].id - 0x6000) {
        case 0:
            orientation = 1;
            break;
        case 1:
            orientation = 3;
            break;
        case 2:
            orientation = 0;
            break;
        case 3:
            orientation = 2;
            break;
        default:
            return false;
        }
        item = furniture[i];
        if (item.IsEmpty()) {
            continue;
        }
        const item::Kind kind = item.GetKind();
        if (kind == 36 || kind == 39 || kind == 40) {
            continue;
        }
        // (the original calls GetItemParamKind twice and tests the second result)
        GetItemParamKind(&item);
        if (GetItemParamKind(&item) != 0) {
            continue;
        }
        Func311860(&rotated, item, orientation);
        layer0->SetFg(rotated, items[i].x, items[i].z);
        AddBit(&set, i);
        placed[i] = rotated;
    }
    if (isLevel0) {
        u32 num = set.count;
        while (num > 5) {
            u32 n = random->getU32(num);
            if (static_cast<u32>(set.count) <= n) {
                continue;
            }
            // (inline, like BitSet32::GetNth) the set index of the rank n
            u32 index;
            for (index = 0; static_cast<s32>(index) < static_cast<s32>(set.num); index++) {
                if (set.bits & (1 << index)) {
                    if (n == 0) {
                        break;
                    }
                    n--;
                }
            }
            if (static_cast<s32>(index) >= static_cast<s32>(set.num) || index >= 10) {
                continue;
            }
            RemoveBit(&set, index);
            layer0->SetFg(SvFgName::s_Empty, items[index].x, items[index].z);
            placed[index] = SvFgName::s_Empty;
            num--;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        if (!placed[i].IsEmpty()) {
            Func6C59BC(&TourData::s_pInstance->m_Seed, &placed[i], hut);
        }
    }
    return true;
}

// (the kept villagers unk_0x1976C as two rows of two)
// 0x00112550
void Func112550(SvNpcData* data)
{
    std::memset(static_cast<void*>(data), 0, sizeof(SvNpcData));
    ClearVillagers(data->npcs);
    for (u32 row = 0; row < 2; row++) {
        for (u32 index = 0; index < 2; index++) {
            ClearVillager(&data->unk_0x1976C[row * 2 + index]);
        }
    }
}

// (the original first calls the constructor 0x00111D5C of the part 0x0004..0x1976C (we have no type for it; its own
// clear calls are overwritten by the clear below) and builds the kept villagers in a type of their own whose constructor
// clears the four; then the data is cleared like Func112550, which the original embeds)
// 0x00112598 (name is ours)
SvNpcData::SvNpcData()
{
    for (u32 row = 0; row < 2; row++) {
        for (u32 index = 0; index < 2; index++) {
            ClearVillager(&unk_0x1976C[row * 2 + index]);
        }
    }
    Func112550(this);
}

// 0x00112188 (name is ours)
u16 PickNewVillagerOfPersonalities(const VillagerQuery* query, const u8* usedBits, bool isFlagged)
{
    u16 id = 0xFFFF;
    BitSet32 left;
    left = *query->personalities;
    VillagerQuery local;
    local.npcs = query->npcs;
    local.num = query->num;
    while (left.count > 0) {
        const u32 personality = left.PickRandom();
        if (personality >= PERSONALITY_NUM) {
            break;
        }
        local.personality = personality;
        const u16 picked = PickNewVillager(&local, usedBits, isFlagged);
        if (picked != 0xFFFF) {
            id = picked;
            break;
        }
        RemoveBit(&left, personality);
    }
    return id;
}

// 0x00112204 (name is ours)
s32 FindVillagerIndexById(u16 id, const SvNpc* npcs, u32 num)
{
    for (u32 i = 0; i < num; i++) {
        if (Func302050(&npcs[i].npc) && npcs[i].npc.villagerId == id) {
            return i;
        }
    }
    return -1;
}

// 0x00111624 (name is ours)
void AddNewVillagers(SvNpc* npcs, const SvTownId* town)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    ClearVillagers(npcs);
    // the villagers that moved to this town from another one (bits of the ids) are used already
    const u8* moved = reinterpret_cast<const u8*>(SvGetMovePlayerPlsNpcInfo());
    if (moved != NULL) {
        for (u16 id = 0; id < VILLAGER_ID_NUM; id++) {
            const u32 byte = id >> 3;
            const u32 bit = 1 << (id & 7);
            if (!(moved[byte] & bit)) {
                continue;
            }
            if (id < VILLAGER_ID_NUM && byte < 50) {
                data->unk_0x19700[byte] |= bit;
                data->unk_0x19732[byte] |= bit;
            }
        }
    }
    g_NpcDayState.unk_0x2 = true;

    BitSet32 personalities;
    personalities.num = PERSONALITY_NUM;
    personalities.bits = 0;
    personalities.count = 0;
    for (u32 n = 0; n < 5; n++) {
        // the number of the villagers of each personality
        u32 counts[PERSONALITY_NUM] = {};
        for (u32 i = 0; i < VILLAGER_NUM; i++) {
            const SvNpc* npc = &npcs[i];
            if (Func302050(&npc->npc) && Func2FE510(npc) < PERSONALITY_NUM) {
                counts[Func2FE510(npc)]++;
            }
        }
        // the personalities with the fewest villagers (not 3 and 7; all others but them when there is none)
        personalities.Clear();
        u32 min = 0xFFFFFFFF;
        for (u32 p = 0; p < PERSONALITY_NUM; p++) {
            if (EXCLUDED_PERSONALITIES & (1 << p)) {
                continue;
            }
            if (counts[p] < min) {
                SetBitsInline(&personalities, 1 << p);
                min = counts[p];
            } else if (counts[p] == min) {
                AddBit(&personalities, p);
            }
        }
        if (personalities.count == 0) {
            SetBitsInline(&personalities, 0x77);
        }
        // a new villager of one of them (in the first empty slot or one of the state 6)
        BitSet32 left;
        left = personalities;
        VillagerQuery query;
        query.npcs = npcs;
        query.num = VILLAGER_NUM;
        while (left.count > 0) {
            const u32 personality = left.PickRandom();
            if (personality >= PERSONALITY_NUM) {
                break;
            }
            query.personality = personality;
            const u16 id = PickNewVillager(&query, data->unk_0x19700, true);
            if (id == 0xFFFF) {
                RemoveBit(&left, personality);
                continue;
            }
            SvNpc* slot = FindFreeVillagerSlot(npcs, true);
            if (slot != NULL) {
                InitVillager(slot, id, 0, town);
                if (id < VILLAGER_ID_NUM && (id >> 3) < 50) {
                    data->unk_0x19700[id >> 3] |= 1 << (id & 7);
                    data->unk_0x19732[id >> 3] |= 1 << (id & 7);
                }
            }
            break;
        }
    }
}

// 0x001118A0 (name is ours)
bool RemoveMovingOutVillager(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    bool result = false;
    const s8 index = data->unk_0x19767[0];
    if (index >= 0) {
        SvNpc* npc = GetVillagerAt(npcs, index);
        if (npc != NULL && Func2FE4C0(npc) && npc != NULL) {
            if (GetMoveState(npc) == 0) {
                Func310C48(GetGardenData()->GetNpcData()->unk_0x1976C, npc);
            }
            Func3110F4(npcs, static_cast<s8>(data->unk_0x19767[0]), npc, true);
            result = true;
        }
        data->unk_0x19767[0] = -1;
    }
    s32 i;
    for (i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = &npcs[i];
        if (!Func302050(&npc->npc)) {
            continue;
        }
        if ((npc->status.isBoxed && !npc->status.hasMoved) || Func3111FC(npc)) {
            break;
        }
    }
    if (i >= static_cast<s32>(VILLAGER_NUM)) {
        i = -1;
    }
    SvNpc* npc = GetVillagerAt(npcs, i);
    if (npc == NULL || !Func2FE4C0(npc) || npc == NULL) {
        return result;
    }
    const u32 state = GetMoveState(npc);
    if (state != 0) {
        data->unk_0x19764 = 1;
        data->unk_0x19765 = 0;
    }
    if (static_cast<s8>(data->unk_0x19764) < 1) {
        return result;
    }
    if (state == 0) {
        Func310C48(GetGardenData()->GetNpcData()->unk_0x1976C, npc);
    }
    data->unk_0x19766 = -1;
    Func3110F4(npcs, i, npc, false);
    return true;
}

// 0x001119C0 (name is ours)
void Func1119C0(SvNpc* npcs, SvPlayer* player, u32 villagers)
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    // not in December and not up to the 10th of January
    if (date->month == 12 || (date->month == 1 && date->day <= 10)) {
        return;
    }
    SvPersonalId* personalId = &player->playerInfo;
    if (!personalId->IsValid()) {
        return;
    }
    // not in the week before and after the birthday of the player
    if (player->playerFlags.unk_0x5_3) {
        nn::fnd::DateTimeParameters birthday;
        if (!event::IsLeapYear(date->year) && player->birthMonth == 2 && player->birthDay == 29) {
            birthday = event::MakeDateTime(date->year, 2, 28, 0, 0, 0, 0);
        } else {
            birthday = event::MakeDateTime(date->year, player->birthMonth, player->birthDay, 0, 0, 0, 0);
        }
        nn::fnd::DateTimeParameters end = *date;
        time::Func30A5AC(&end, 7, 0, 0, 0);
        nn::fnd::DateTimeParameters begin = *date;
        time::Func30A5AC(&begin, -7, 0, 0, 0);
        if (IsDateInRange(birthday, begin, end)) {
            return;
        }
    }
    if (player->unk_0x8F38 - 1 >= 10) {
        return;
    }

    // the candidates: villagers that are not sick, not the ones of unk_0x19766 or moving out, not in villagers, with a
    // record of the player in a band up to 2 whose date3 is unset or (by chance) long enough ago
    BitSet32 candidates;
    candidates.num = VILLAGER_NUM;
    candidates.bits = 0;
    candidates.count = 0;
    const s32 sick = GetSickVillager(npcs, false);
    const s32 excluded = static_cast<s8>(SvNpcData::FromNpcs(npcs)->unk_0x19766);
    s32 movingOut;
    for (movingOut = 0; movingOut < static_cast<s32>(VILLAGER_NUM); movingOut++) {
        SvNpc* npc = &npcs[movingOut];
        if (!Func302050(&npc->npc)) {
            continue;
        }
        if ((npc->status.isBoxed && !npc->status.hasMoved) || Func3111FC(npc)) {
            break;
        }
    }
    if (movingOut >= static_cast<s32>(VILLAGER_NUM)) {
        movingOut = -1;
    }
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = GetVillagerAt(npcs, i);
        if (npc == NULL || !Func2FE4C0(npc) || npc == NULL || !Func302050(&npc->npc)) {
            continue;
        }
        if (i == sick || i == excluded || i == movingOut) {
            continue;
        }
        const u32 bit = 1 << i;
        if (villagers & bit) {
            continue;
        }
        const SvNpcHomeHistory* record = Func309D90(npc, personalId);
        if (record == NULL || GetValueBand(record->flags.unk_0x3_1) > 2) {
            continue;
        }
        const SvDate* last = &record->date3;
        if (last->year != 0 && last->month != 0 && last->day != 0) {
            const s32 chance = Func2FF638(100);
            nn::fnd::DateTimeParameters lastDate = event::Func30A478(last);
            if (chance >= time::Func2FD4D8(date, &lastDate, true) + 10) {
                continue;
            }
        }
        AddBit(&candidates, i);
    }
    if (candidates.count <= 0) {
        return;
    }

    // a random one of them writes a letter (with a present when 0..399 is below its value unk_0x3_1)
    SvNpc* npc = GetVillagerAt(npcs, candidates.PickRandom());
    if (npc == NULL || !Func2FE4C0(npc) || npc == NULL) {
        return;
    }
    const SvNpcHomeHistory* history = Func30A1C4(npc, personalId);
    if (history == NULL) {
        return;
    }
    sead::FixedSafeString<32> file;
    const u32 personality = Func2FE510(npc);
    SvFgName paper = Func30DE0C(personality);
    SvFgName present(SvFgName::s_Empty);
    const s32 label = Func2FF638(10);
    if (Func2FF638(400) < history->flags.unk_0x3_1) {
        file.format("Mail_%s_SendPresent", AcNpcNml::TalkRcpt::s_PersonalityCodes[personality]);
        present = Func166CE8(personalId, personality, label, &paper);
    } else {
        file.format("Mail_%s_SendNormal", AcNpcNml::TalkRcpt::s_PersonalityCodes[personality]);
    }
    SvMail mail;
    Func30DFEC(&mail, file.getCString(), label + 1, npc, personalId, &paper, NULL);
    if (!present.IsEmpty()) {
        mail.Func769154(present, 1);
    }
    Func30D88C(npc, &mail, personalId, 0, 1, NULL);
}

// 0x001122AC (name is ours)
bool Func1122AC()
{
    const SvLeifShop* leif = &GetGardenPlus()->data.townData.shops.leif;
    if (leif == NULL || !Func71D2D8(leif) || !Func71CFB0(leif) || leif->unlockStatus != 4 ||
        BsNpcMgr::HasCleaningVisit() || Func309C6C(11, time::GetCurrentDate())) {
        return false;
    }
    return true;
}

// the field AddUnk0x4_1 of the record is increased; when the current stage is the house of the villager, also the
// field AddUnk0x4_4 (called by AcNpcNml)
// (the members are built: the design, the melody, the time, the items, the 16 records, the letters, the years ...)
// 0x00113D2C (name is ours)
SvNpc::SvNpc()
{
    ClearVillager(this);
}

// 0x00113EE4 (name is ours)
void Func113EE4(SvNpcHomeHistory* entry, SvNpc* npc)
{
    entry->flags.AddUnk0x4_1(1);
    // (the original searches the villager twice; the first result is not used)
    FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM);
    if (stage::GetNpcHouseIndex(stage::GetCurrent()) == FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM)) {
        entry->flags.AddUnk0x4_4(1);
    }
}

// 0x00113F34 (name is ours)
void Func113F34(SvNpcHomeHistory* entry, SvPlayer* player)
{
    u32 value = entry->unk_0xB6_3 + 1;
    if (value > 3) {
        value = 3;
    }
    SvNpc* npcs = GetGardenData()->GetNpcData()->npcs;
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = GetVillagerAt(npcs, i);
        if (npc == NULL || !Func2FE4C0(npc) || npc == NULL) {
            continue;
        }
        for (u32 j = 0; j < HOME_HISTORY_NUM; j++) {
            if ((j < HOME_HISTORY_NUM ? &npc->home[j] : NULL) != entry) {
                continue;
            }
            // the record belongs to this villager: the points with the player
            SvPlayer* target = player;
            if (target == NULL) {
                target = Func3091F0(Func3091E4());
            }
            if (target != NULL) {
                const s32 points = Func311D04(npc, value, &target->playerInfo, 1);
                if (points > 0) {
                    AddPermitPoints(target, points, true);
                }
            }
            return;
        }
    }
}

// 0x00113FF0 (name is ours)
SvNpcHomeHistory* CopyNpcHomeHistory(SvNpcHomeHistory* dst, const SvNpcHomeHistory* src)
{
    return static_cast<SvNpcHomeHistory*>(std::memcpy(static_cast<void*>(dst), src, sizeof(SvNpcHomeHistory)));
}

// (the original builds the members: the two item lists by __aeabi_vec_ctor (they become empty), the item, the letters
// (cleared like ClearPlayerLetters, which it embeds), the flags (their constructor 0x001E0684, not written), the time and
// the dates; then the record is cleared)
// 0x00113FFC (name is ours)
SvNpcHomeHistory::SvNpcHomeHistory()
{
    for (u32 i = 0; i < 8; i++) {
        unk_0x62[i] = SvFgName::s_Empty;
    }
    for (u32 i = 0; i < 8; i++) {
        unk_0x82[i] = SvFgName::s_Empty;
    }
    ClearPlayerLetters(playerLetters);
    ClearNpcHomeHistory(this);
}

// 0x001140A0 (name is ours)
void SetKeptVillager(SvNpc* list, const SvNpc* npc, u32 row, u32 index)
{
    if (!Func3111FC(npc) && !Func313844(npc->npc.villagerId)) {
        return;
    }
    if (row >= 2 || index >= 2) {
        return;
    }
    SvNpc* kept = &list[row * 2 + index];
    std::memcpy(static_cast<void*>(kept), npc, sizeof(SvNpc));
    if (row == 1 && index == 1) {
        SvNpc* last = &list[3];
        last->unk_0x2514 = index - 2;
        last->letter[4].Clear();
        for (u32 i = 0; i < 4; i++) {
            last->letter[i].Clear();
            GetNpcYears(last)[static_cast<u8>(i)] = NPC_DEFAULT_YEAR;
        }
        SetDefaultCatchphrase(last);
        ResetNpcDesignShirt(last);
    }
    if (GetRegionIndexOf(npc->townId1.region) != GetRegionIndex()) {
        SetDefaultCatchphrase(kept);
    }
}

// ---- the villager table entries ----

// 0x00112788 (name is ours)
s32 Func112788(const void* npc)
{
    const VillagerEntry* entry = static_cast<const VillagerEntry*>(npc);
    return entry != NULL ? entry->birthDay : 1;
}

// 0x00112798 (name is ours)
bool Func112798(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk21_6 : false;
}

// 0x001127A6 (name is ours)
bool Func1127A6(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk21_7 : false;
}

// 0x001127B2 (name is ours)
bool Func1127B2(const VillagerEntry* entry)
{
    return entry != NULL ? (entry->unk1F >> 3) & 1 : false;
}

// 0x00112E0C (name is ours)
u8 Func112E0C(const VillagerEntry* entry)
{
    return entry != NULL ? entry->fashionLooks[0] : 0;
}

// 0x00112FE8 (name is ours)
s32 Func112FE8(const void* npc)
{
    const VillagerEntry* entry = static_cast<const VillagerEntry*>(npc);
    return entry != NULL ? entry->birthMonth >> 4 : 1;
}

// 0x00112FF6 (name is ours)
u8 Func112FF6(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk6 : 0;
}

// 0x00112FFE (name is ours)
u8 Func112FFE(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk7 : 0;
}

// ---- the villagers ----

// 0x00112D48 (name is ours)
void Func112D48(SvNpc* npc, s32 index, const SvFgName* item, s32 value)
{
    if (static_cast<u32>(index) >= 16) {
        return;
    }
    if (index >= 12) {
        SetNpcFurnitureB(npc, index - 12, item);
    } else if (index >= 10) {
        if (index == 10) {
            SetNpcFurniture14(npc, item);
        } else {
            SetNpcFurniture15(npc, item);
        }
    } else {
        SetNpcFurnitureA(npc, index, item);
    }
    if (value != 0) {
        ItemBytes bytes;
        Func3121E8(&bytes, FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM), item, index);
        SendNpcPacket17(netgame::PLAYER_NO_TARGET_ALL, reinterpret_cast<const u32*>(&bytes));
    }
}

// 0x00112DB0 (name is ours)
void ResetNpcForMoveIn(SvNpc* npc)
{
    npc->unk_0x2514 = 0xFF;
    ClearNpcLetters(npc);
    SetDefaultCatchphrase(npc);
    ResetNpcDesignShirt(npc);
}

// 0x00112E1C (name is ours)
bool Func112E1C(SvNpc* npc, const SvFgName* item)
{
    if (item->IsEmpty() || Func30BB68(item)) {
        npc->unk_0x8E6 = *item;
        return true;
    }
    return false;
}

// 0x00112FB0 (name is ours)
void Func112FB0(SvNpc* npc, s32 value, SvPlayer* player, s32 c)
{
    if (player == NULL) {
        player = Func3091F0(Func3091E4());
    }
    if (player == NULL) {
        return;
    }
    s32 points = Func311D04(npc, value, &player->playerInfo, c);
    if (points > 0) {
        AddPermitPoints(player, points, true);
    }
}

// 0x00113008 (name is ours)
SvNpcHomeHistory* Func113008(SvNpc* npc, SvPlayer* player, bool a)
{
    SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
    if (history != NULL) {
        return history;
    }
    u32 index;
    for (index = 0; index < HOME_HISTORY_NUM; index++) {
        if (!npc->home[index].unk_0x0.IsValid()) {
            break;
        }
    }
    if (index >= HOME_HISTORY_NUM) {
        index = SelectNpcHomeHistory(Func106330, &npc->home[0], &npc->home[HOME_HISTORY_NUM]);
        if (index >= HOME_HISTORY_NUM) {
            index = SelectNpcHomeHistory(Func106204, &npc->home[0], &npc->home[HOME_HISTORY_NUM]);
        }
    }
    if (index >= HOME_HISTORY_NUM) {
        return NULL;
    }
    history = &npc->home[index];
    if (history != NULL) {
        SetupNpcHomeHistory(history, player, a, NULL, NULL);
    }
    return history;
}

// 0x0011309C (name is ours)
void ClearNpcLetters(SvNpc* npc)
{
    npc->letter[NPC_LETTER_NUM - 1].Clear();
    for (s32 i = 0; i < 4; i++) {
        npc->letter[i].Clear();
        GetNpcYears(npc)[static_cast<u8>(i)] = NPC_DEFAULT_YEAR;
    }
}

// 0x001130E0 (name is ours)
void ClearNpcRecordFlags(SvNpc* npc)
{
    ClearNpcStatusUnk2_0(npc);
    for (s32 i = 0; i < static_cast<s32>(HOME_HISTORY_NUM); i++) {
        SvNpcHomeHistoryFlags* flags = &npc->home[i].flags;
        flags->unk_0x2_1 = 0;
        flags->unk_0x2_2 = 0;
        flags->unk_0x6_1 = 0;
        flags->unk_0x6_3 = 0;
    }
}

// 0x00113118 (name is ours)
void SetNpcUnk8BE(SvNpc* npc, s32 days, const nn::fnd::DateTimeParameters* date)
{
    nn::fnd::DateTimeParameters day;
    if (date != NULL) {
        day = *date;
    } else {
        day = *time::GetCurrentDate();
    }
    Func312848(&day, days, 0, 0, 0);
    npc->unk_0x8BE = Func31285C(&day);
}

// 0x00113168 (name is ours)
void SetNpcMelodyToTownTune(SvNpc* npc)
{
    reinterpret_cast<SvMailMelody&>(npc->melody) =
        reinterpret_cast<const SvMailMelody&>(GetGardenPlus()->data.townData.townTune);
    Func312870(npc);
}

// 0x00113190 (name is ours)
void UpdateNpcDecemberItem(SvNpc* npc)
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    SvFgName* item = &npc->unk_0x8EA;
    if (!Func312888(npc) || date.month != 12 || date.day > 24) {
        *item = SvFgName::s_Empty;
        return;
    }
    if (!item->IsEmpty() && npc->unk_0x2490 == date.year) {
        return;
    }
    SvFgNameSet set;
    set.AddAllCategories();
    SvNpc* npcs = GetTownVillagers();
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* other = GetVillagerAt(npcs, i);
        if (other == NULL || !Func2FE4C0(other) || other == NULL || other == npc) {
            continue;
        }
        if (!other->unk_0x8EA.IsEmpty()) {
            RemoveFgName(&set, &other->unk_0x8EA);
        }
    }
    *item = PickFgName(&set);
    Func5B8CC0(npc, date.year);
}

// 0x0011328C (name is ours)
void ResetNpcYears(SvNpc* npc)
{
    npc->birthdayLetterYears[0] = NPC_DEFAULT_YEAR;
    npc->birthdayLetterYears[1] = NPC_DEFAULT_YEAR;
    npc->birthdayLetterYears[2] = NPC_DEFAULT_YEAR;
    npc->birthdayLetterYears[3] = NPC_DEFAULT_YEAR;
    for (u32 i = 0; i < HOME_HISTORY_NUM; i++) {
        SvNpcHomeHistory* history = &npc->home[i];
        if (history != NULL && history->unk_0x0.IsValid()) {
            history->flags.unk_0x7_5 = 0;
        }
    }
    event::Func30F6DC(&npc->date2, time::GetCurrentDate());
}

// 0x001132F8 (name is ours)
void SetCommonCatchphrase(SvNpc* npc)
{
    char16 buffer[11];
    script::WordPtr word(buffer, 11);
    if (script::StrMgr::s_pInstance->GetString(&word, "STR_Common", STR_COMMON_UNKNOWN_39)) {
        script::WordPtrSv catchphrase(GetNpcCatchphrase(npc));
        catchphrase.CopyFrom(word);
    }
}

// 0x00113348 (name is ours)
void ResetNpcRecordDailyFlags(SvNpc* npc, s32 days)
{
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    for (u32 i = 0; i < HOME_HISTORY_NUM; i++) {
        SvNpcHomeHistoryFlags* flags = &npc->home[i].flags;
        flags->unk_0x4_1 = 0;
        flags->unk_0x4_4 = 0;
        flags->unk_0x6_2 = 0;
        flags->unk_0x6_6 = 0;
        flags->unk_0x7_0 = 0;
        // (kept only on New Year's Day after one day)
        if (days != 1 || today->month != 1 || today->day != 1) {
            flags->unk_0x7_1 = 0;
        }
        flags->unk_0x7_2 = 0;
        flags->unk_0x7_6 = 0;
        flags->unk_0x5_2 = 0;
        if (IsVillagerBirthday(npc, NULL)) {
            flags->unk_0x5_6 = 0;
        } else if (GetNpcBirthdayYear(npc, 7, 0, NULL) == -1) {
            flags->unk_0x5_1 = 0;
        }
        flags->unk_0x5_4 = 0;
        flags->unk_0x5_5 = 0;
        flags->unk_0x6_0 = 0;
        flags->unk_0x7_7 = 0;
        flags->unk_0x8_1 = 0;
        flags->unk_0x8_2 = 0;
    }
}

// 0x00113410 (name is ours)
void SendNpcItemPacket(SvNpc* npc, const SvFgName* item, s32 index)
{
    ItemBytes bytes;
    Func3121E8(&bytes, FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM), item, index);
    SendNpcPacket17(netgame::PLAYER_NO_TARGET_ALL, reinterpret_cast<const u32*>(&bytes));
}

// 0x00113448 (name is ours)
void ClearNpcPlayerLetters(SvNpc* npc)
{
    for (s32 i = 0; i < 4; i++) {
        npc->letter[i].Clear();
        GetNpcYears(npc)[static_cast<u8>(i)] = NPC_DEFAULT_YEAR;
    }
}

// 0x00113480 (name is ours)
void Func113480(SvNpc* npc)
{
    for (u32 i = 0; i < HOME_HISTORY_NUM; i++) {
        SvNpcHomeHistory* history = &npc->home[i];
        if (history->unk_0x0.IsValid()) {
            history->flags.unk_0x6_5 = 0;
        }
    }
}

// 0x001134AC (name is ours)
void Func1134AC(SvNpc* npc, const void* data)
{
    if (npc->status.unk_0x2_2) {
        return;
    }
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    if (data != NULL && entry != NULL) {
        sead::FixedSafeString<20> infoModel(sead::SafeStringBase<char>(GetCampingCarInfoModelName(const_cast<NpcCampingCarInfo*>(static_cast<const NpcCampingCarInfo*>(data)))));
        if (infoModel.isEqual(sead::SafeStringBase<char>(GetVillagerModelName(const_cast<VillagerEntry*>(entry))))) {
            u32 takenMask = 0;
            for (s32 i = 0; i < 10; i++) {
                SvFgName item = Func30B5A8(npc, i);
                SvFgName taken = TakeCampingCarItem(npc, &takenMask, &item, data);
                SetNpcFurnitureA(npc, i, &taken);
            }
            for (s32 i = 0; i < 4; i++) {
                SvFgName item = Func31082C(npc, i);
                SvFgName taken = TakeCampingCarItem(npc, &takenMask, &item, data);
                SetNpcFurnitureB(npc, i, &taken);
            }
            {
                SvFgName item = GetNpcFurniture14(npc);
                SvFgName taken = TakeCampingCarItem(npc, &takenMask, &item, data);
                SetNpcFurniture14(npc, &taken);
            }
            {
                SvFgName item = GetNpcFurniture15(npc);
                SvFgName taken = TakeCampingCarItem(npc, &takenMask, &item, data);
                SetNpcFurniture15(npc, &taken);
            }
        }
    }
    Func5B8CA8(npc);
}

// 0x001135F4 (name is ours)
s32 DressNpcInAbleDesign(SvNpc* npc, bool isCopyDesign)
{
    SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    const SvFgName* able = shops->ableSisters.items;
    if (able == NULL) {
        return -1;
    }
    // the displays whose design is for sale
    BitSet32 displays;
    displays.num = ABLE_DISPLAY_NUM;
    displays.bits = 0;
    displays.count = 0;
    for (u32 i = ABLE_DISPLAY_SLOT; i < ABLE_SLOT_NUM; i++) {
        SvFgName item = Func713EC0(able, i);
        if (Func76BEB0(&item)) {
            AddBit(&displays, i - ABLE_DISPLAY_SLOT);
        }
    }
    // not the design the villager wore last
    s32 last = static_cast<s8>(npc->unk_0x2514);
    if (static_cast<u32>(last) < ABLE_DISPLAY_NUM) {
        RemoveBit(&displays, last);
    }
    if (displays.count <= 0) {
        return -1;
    }
    s32 display = displays.PickRandom();
    npc->unk_0x2514 = display;
    s32 villager = FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM);
    SvFgName shirt(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    Func304EA0(&shirt, 1, villager, 0);
    npc->shirt = shirt;
    if (isCopyDesign) {
        npc->pattern.Assign(shops->ableSisters.displays.GetDesign(display));
    }
    return display;
}

// 0x00113704 (name is ours)
void SetNpcBirthdayWords(const SvNpc* npc, script::Phrase* phrase)
{
    script::WordNumDigit month;
    script::WordNumDigit day;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    switch (GetRegion()) {
    case event::REGION_EUROPE_ENGLISH:
    case event::REGION_EUROPE_SPANISH:
    case event::REGION_EUROPE_FRENCH:
    case event::REGION_EUROPE_ITALIAN:
    case event::REGION_EUROPE_GERMAN:
    case event::REGION_AMERICA_SPANISH:
    case event::REGION_AMERICA_FRENCH:
        month.Func312CD4(entry != NULL ? entry->birthMonth >> 4 : 1, 2, 6, 4);
        day.Func312CD4(entry != NULL ? entry->birthDay : 1, 2, 6, 4);
        break;
    default:
        month.Func312CD4(entry != NULL ? entry->birthMonth >> 4 : 1, 10, 10, 4);
        day.Func312CD4(entry != NULL ? entry->birthDay : 1, 10, 10, 4);
        break;
    }
    phrase->SetTag4_6(month, 0);
    phrase->SetTag4_6(day, 1);
}

// 0x001137D4 (name is ours)
void ClearNpcDesign(SvNpc* npc)
{
    npc->pattern.Clear();
    SvFgName shirt = GetNpcShirt(npc);
    if (!Func30F704(&shirt)) {
        return;
    }
    if (GetNpcGender(&npc->npc) != 0) {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_RED_GYM_TEE));
        SetNpcShirt(npc, &tee);
    } else {
        SvFgName tee(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_GYM_TEE));
        SetNpcShirt(npc, &tee);
    }
}

// 0x00113840 (name is ours)
SvMail* Func113840(SvNpc* npc, SvPlayer* player)
{
    if (player == NULL) {
        return NULL;
    }
    // a random letter of the villager that is not from the player (the last letter counts first)
    const SvPersonalId* id = &player->playerInfo;
    SvMail* result = NULL;
    s32 num = 0;
    SvMail* last = &npc->letter[NPC_LETTER_NUM - 1];
    const SvPersonalId* sender = Func311C40(last);
    if (sender != NULL && !IsSamePersonalId(sender, id)) {
        num = 1;
        result = last;
    }
    for (s32 i = 0; i < 4; i++) {
        SvMail* letter = &npc->letter[i];
        sender = Func311C40(letter);
        if (sender != NULL && !IsSamePersonalId(sender, id)) {
            num++;
            if (Func2FF638(num) == 0) {
                result = letter;
            }
        }
    }
    return result;
}

// 0x001138BC (name is ours)
void Func1138BC(SvNpc* npc, s32 index)
{
    u32 villager = FindVillagerIndex(&npc->npc, GetTownVillagers(), VILLAGER_NUM);
    if (villager < VILLAGER_NUM) {
        g_UnknownAD655C[villager] |= 1 << index;
    }
}

// 0x001138F4 (name is ours)
void CopyNpc(SvNpc* dst, const SvNpc* src)
{
    std::memcpy(dst, src, sizeof(SvNpc));
}

// 0x00114178 (name is ours)
void ClearKeptVillager(SvNpc* list, u32 row, u32 index)
{
    if (row < 2 && index < 2) {
        ClearVillager(&list[row * 2 + index]);
    }
}

// 0x001141BC (name is ours)
u8 Func1141BC(u32 value)
{
    return GetValueBand(value);
}

// 0x001141E8 (name is ours)
SvNpcDataUnk19574::SvNpcDataUnk19574()
{
    // (only the date is built)
}

// 0x001141F4 (name is ours)
void AddToNpcDataUnk19574List(SvNpcDataUnk19574* list, const SvPersonalId* player)
{
    const u32 playerHash = HashPlayerId(&player->playerData);
    const u32 townHash = HashTownId(&player->townData);
    for (u32 i = 0; i < 16; i++) {
        if (list[i].unk_0x0[0] == playerHash && list[i].unk_0x0[1] == townHash) {
            return;
        }
    }
    u32 slot;
    for (slot = 0; slot < 16; slot++) {
        const SvDate& date = list[slot].unk_0x8;
        if (date.year == 0 || date.month == 0 || date.day == 0) {
            goto found;
        }
    }
    {
        SvGardenData* data = &GetGardenPlus()->data;
        const u32 ownTown = HashTownId(&data->townData.townData1);
        u32 playerHashes[4];
        u32 num = 0;
        const u32 hash = HashPlayerId(&player->playerData);
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* townPlayer = Func302030(&data->players, static_cast<u8>(i));
            if (townPlayer != NULL) {
                playerHashes[num++] = HashPlayerId(&townPlayer->playerInfo.playerData);
            }
        }
        SvDate oldest(2199, 12, 31);
        u32 oldestIndex = 0;
        for (slot = 0; slot < 16; slot++) {
            SvNpcDataUnk19574* entry = &list[slot];
            if (event::CompareSvDate(&entry->unk_0x8, oldest.year, oldest.month, oldest.day) < 0) {
                event::SetSvDate(&oldest, entry->unk_0x8.year, entry->unk_0x8.month, entry->unk_0x8.day);
                oldestIndex = slot;
            }
            if (entry->unk_0x0[1] != ownTown) {
                continue;
            }
            // (the player of the argument is tested, not the one of the entry)
            u32 k;
            for (k = 0; k < num; k++) {
                if (playerHashes[k] == hash) {
                    break;
                }
            }
            if (k >= num) {
                goto found;
            }
        }
        slot = oldestIndex;
    }
found:
    list[slot].unk_0x0[0] = HashPlayerId(&player->playerData);
    list[slot].unk_0x0[1] = HashTownId(&player->townData);
    event::GetTodaySvDate(&list[slot].unk_0x8, true);
}

// an item of some kinds (furniture, clothing, umbrellas, bugs, fish, fossils, gyroids, plants, art) is put at the front
// of a list of eight items (SvNpcHomeHistory::unk_0x62 / unk_0x82); the last one drops out, other kinds are ignored
// 0x0011438C (name is ours)
void Func11438C(SvFgName* items, const SvFgName* item)
{
    switch (item->GetKind()) {
    case item::KIND_DUMMY_WALL:
    case item::KIND_CARPET:
    case item::KIND_DUMMY_FTR:
    case item::KIND_TOPS:
    case item::KIND_CAP:
    case item::KIND_ACCE:
    case item::KIND_UMBRELLA:
    case item::KIND_INSECT:
    case item::KIND_FISH:
    case item::KIND_FOSSIL:
    case item::KIND_HANIWA:
    case item::KIND_SEED:
    case item::KIND_SEEDLING:
    case item::KIND_SEEDLING_BUSH:
    case item::KIND_FLOWER:
    case item::KIND_PICTURE:
    case item::KIND_FAKE_PICTURE:
    case item::KIND_SCULPTURE:
    case item::KIND_FAKE_SCULPTURE:
        for (u32 i = 7; i > 0; i--) {
            items[i] = items[i - 1];
        }
        items[0] = *item;
        break;
    default:
        break;
    }
}

// (the filters of SelectNpcHomeHistory; they lie between the field placers of the original)
// a record of another town
// 0x00106204 (name is ours)
bool Func106204(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players)
{
    (void)players;
    return !IsSameTownId(town, &entry->unk_0x0.townData);
}

// a record of the town whose player is not one of the players
// 0x00106330 (name is ours)
bool Func106330(SvNpcHomeHistory* entry, SvTownId* town, SvPlayerData* players)
{
    if (!IsSameTownId(town, &entry->unk_0x0.townData) || Func2FF70C(players, &entry->unk_0x0.playerData)) {
        return false;
    }
    return true;
}
