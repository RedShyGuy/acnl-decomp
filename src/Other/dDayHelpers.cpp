// Helpers that the day change of the town calls, spread over the binary (Other/dDayHelpers.h; names are ours unless noted).

#include "Other/dDayHelpers.h"

#include "Ac/dAcFtrExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcId.h"
#include "Other/dAddressBook.h"
#include "Other/dCatalogList.h"
#include "Other/dHelpers2F.h"
#include "Other/dDayHelpers2.h"
#include "Other/dHelpers31.h"
#include "Sc/dScStageExtern.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvNpcDay.h"
#include "Other/dHelpers30.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Sv/dMailItemWord.h"
#include "Sv/dSvPersonalId.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvStrc.h"
#include "field/dFieldBuilderUtil.h"
#include "event/event_Api.h"
#include "field/field_Extern.h"
#include "field/dStrcMap.h"
#include "math/dRandom.h"
#include "netgame/dSaveBlock.h"
#include "netgame/dNetGameMgr.h"
#include "Other/dFriendList.h"
#include "netgame/netgame_Api.h"
#include "ssys/ma/dFileData.h"
#include "stage/stage_Extern.h"
#include "time/time_Extern.h"

#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvTown.h"
#include "event/event_Extern.h"
#include "script/dScriptExtern.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include "Sv/dSvNpcRequests.h"

#include <string.h>

namespace {
// the players of the town
const u32 TOWN_PLAYER_NUM = 4;

} // namespace

// (the items of the layout 2 of the grounds)
// 0x00318FDC
bool Func318FDC(FgDataItem* out, u32 size, u32 bg)
{
    g_FgDataLayouts[2].GetItems(out, size, bg);
    return true;
}

namespace item {
// 0x00A1938C
ssys::ma::FileData g_ItemParamFile;
// 0x00A1939C
ssys::ma::FileData g_KindParamFile;
// 0x00A193AC
ssys::ma::FileData g_OutfitParamFile;

} // namespace item

// 0x003189EC (not in a dream town: the first active event whose kind has the low bits 0)
u8 Func3189EC()
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
            if ((event->m_Info.kind & 3) == 0) {
                return event->m_Info.id;
            }
        }
    }
    return event::EVENT_ID_NONE;
}

// 0x00319770 (the spot x, z of the layer of the room of the stage becomes active / inactive)
void Func319770(s32 x, s32 z, u8 layer, u32 value, u32 stage)
{
    SvRoomActiveLayers* layers = Func5831D0(stage);
    if (layers == NULL) {
        return;
    }
    u16* row = &layers->layers[layer & 1].activeStates[z & 15];
    const u16 bit = 1 << (x & 15);
    if (value != 0) {
        *row |= bit;
    } else {
        *row &= ~bit;
    }
}

// 0x002D4FA4 (the item of the box of the island at the index, if it can be in the inventory)
bool Func2D4FA4(SvFgName* islandBox, u32 index, const SvFgName& item)
{
    if (index >= 40) {
        return false;
    }
    SvFgName copy(item);
    if (!copy.PrepareForInventory()) {
        return false;
    }
    islandBox[index] = copy;
    return true;
}

// 0x0032CE3C
void SvTownDataUnk1C7A8::Func32CE3C()
{
    if (!time::SvTimeIsValid(&unk_0x0) || !unk_0x0.Func75A6C8(1)) {
        time::SvTimeClear(&unk_0x0);
        std::memset(designPlayers, 0xFF, sizeof(designPlayers));
        std::memset(designs, 0, sizeof(designs));
    }
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    time::SvTimeSet(&unk_0x0, today);
}

// 0x00725C1C
s32 SvTownDataUnk1C7A8::GetDesignNum() const
{
    s32 num = 0;
    for (s32 i = 0; i < 10; i++) {
        if (static_cast<u32>(designPlayers[i]) < netgame::PLAYER_NO_MAX) {
            num++;
        }
    }
    return num;
}

// 0x00725C48
s32 SvTownDataUnk1C7A8::GetDesignPlayer(s32 index) const
{
    return designPlayers[index];
}

// 0x00725C54
s32 SvTownDataUnk1C7A8::GetDesign(s32 index) const
{
    return designs[index];
}

// 0x00725C60
bool SvTownDataUnk1C7A8::HasOtherPlayerDesign() const
{
    const s32 own = SvGetPlayerSaveNo();
    if (own < netgame::PLAYER_NO_MAX) {
        for (s32 i = 0; i < 10; i++) {
            if (static_cast<u32>(designPlayers[i]) < netgame::PLAYER_NO_MAX && designPlayers[i] != own) {
                return true;
            }
        }
    }
    return false;
}

// 0x00725CB4
bool SvTownDataUnk1C7A8::IsDesignUsed(s32 index) const
{
    return static_cast<u32>(designPlayers[index]) < netgame::PLAYER_NO_MAX;
}

// 0x004DE31C
void Func4DE31C(u32 unknown)
{
    SvPlayerData* players = &GetGardenData()->players;
    SvNpcData* npcData = GetGardenData()->GetNpcData();
    if (unknown != 0) {
        ClearNpcDataUnk19574List(npcData->villagers.unk_0x19570);
    } else {
        npcData->villagers.unk_0x185F2.ClearNpcDataUnk1767A();
        ClearNpcDataUnk19574List(npcData->villagers.unk_0x19630);
    }
    for (s32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        if (unknown != 0) {
            player->unk_0x8F77.unk_0x1D_1 = 0;
            player->playerFlags.SetUnk_0x28_2(0);
        } else {
            player->unk_0x8F77.unk_0x1D_2 = 0;
            player->unk_0x8F77.unk_0x1D_3 = 0;
            player->playerFlags.SetUnk_0x29_4(0);
        }
    }
}

// (g_UnknownA83B90+0x7F8 = g_UnknownA84388)
// 0x0051D8A4
s32 Func51D8A4()
{
    return g_UnknownA84388;
}

// 0x0051D8B4 (name is ours; no caller in code.bin, meaning unknown)
// when the id is one of the eleven of the villager manager (g_UnknownA84348), g_UnknownA8439F is cleared and the manager
// gets Func51EE80 with 0
void Func51D8B4(u16 id)
{
    for (s32 i = 0; i < 11; i++) {
        if (g_UnknownA84348[i] == id) {
            g_UnknownA8439F = 0;
            Func51EE80(&g_UnknownA83B90, 0);
            return;
        }
    }
}

namespace {
// 0x00881644
const u32 s_UnknownA83B90Limits[8] = {13, 13, 13, 13, 13, 13, 13, 13};
} // namespace

// 0x0051DE78
void Func51DE78(u32 personality)
{
    g_UnknownA8438C = GetRandom(s_UnknownA83B90Limits[personality]);
}

// 0x0056DF70
void MakePlayerName(script::WordFix<9>* word, const char16* name, u32 sex)
{
    script::WordCPtrSv text(name, 9);
    static_cast<script::IWord*>(word)->Copy(text);
    u8 color = sex == 0 ? 1 : 2;
    script::WordInfo* info = static_cast<script::IWord*>(word)->GetInfo();
    if (info != NULL) {
        info->color = color;
    }
}

namespace {
// (inline) one of two flags of a byte by a random roll out of 100: the first below 30, else the second below limit
inline void RollFlagPair(u8* bits, u32 first, u32 second, u32 limit)
{
    u32 roll = GetRandom(100);
    if (roll < 30) {
        *bits |= first;
    } else if (roll < limit) {
        *bits |= second;
    }
}
} // namespace

// (the flags are read byte by byte; the field is one u16 in SvTownData, its bits are not laid out yet)
// 0x002D4CBC
void Func2D4CBC(u16* flags, s32 days)
{
    u8* bits = reinterpret_cast<u8*>(flags);
    u32 limit = 50;
    const nn::fnd::DayOfWeek weekday = time::GetCurrentDate()->dayOfWeek;
    if (weekday == nn::fnd::DAY_OF_WEEK_SUNDAY || weekday == nn::fnd::DAY_OF_WEEK_SATURDAY) {
        limit = 80;
    }
    if (days == 0 && (bits[1] & 0x40) != 0) {
        return;
    }
    *flags = 0;
    RollFlagPair(&bits[0], 0x01, 0x02, limit);
    RollFlagPair(&bits[0], 0x04, 0x08, limit);
    RollFlagPair(&bits[0], 0x10, 0x20, limit);
    RollFlagPair(&bits[0], 0x40, 0x80, limit);
    u32 roll = GetRandom(100);
    if (roll < limit) {
        bits[1] |= 0x01;
    }
    RollFlagPair(&bits[1], 0x02, 0x04, limit);
    roll = GetRandom(100);
    u32 step = (weekday == nn::fnd::DAY_OF_WEEK_SUNDAY || weekday == nn::fnd::DAY_OF_WEEK_SATURDAY) ? 30 : 20;
    if (roll < step) {
        bits[1] |= 0x08;
    } else if (roll < step * 2) {
        bits[1] |= 0x10;
    } else if (step * 3 > roll) {
        bits[1] |= 0x20;
    }
    bits[1] |= 0x40;
}

namespace {
// (inline) the items of a kind in the pockets of a player become the dust version of the item
inline void TurnPocketItemsToDust(SvPlayerInventory* inventory, item::Kind kind, item::Kind dustKind,
                                                SvFgName::Name name)
{
    for (u32 slot = 0; slot < 16; slot++) {
        if (inventory->GetItem(slot)->GetKind() == kind) {
            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            SvFgName dust(static_cast<SvFgName::ID>(name));
            dust.ChangeKind(kind, dustKind);
            Func2BFF98(inventory, slot, &dust, 0, 1);
        }
    }
}
} // namespace

// 0x0024C7A4
void Func24C7A4(s32 days)
{
    bool isExpired;
    if (days != 0) {
        SvPlayerData* players = &GetGardenData()->players;
        for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player == NULL) {
                continue;
            }
            TurnPocketItemsToDust(&player->inventory, item::KIND_SANTA_SACK, item::KIND_SANTA_SACK_DUST,
                                  SvFgName::NAME_SANTA_BAG);
            if (player->playerAppearance.playerOutfit.GetHeldItem()->GetKind() == item::KIND_SANTA_SACK) {
                SvFgName dust(static_cast<SvFgName::ID>(SvFgName::NAME_SANTA_BAG));
                dust.ChangeKind(item::KIND_SANTA_SACK, item::KIND_SANTA_SACK_DUST);
                player->playerAppearance.playerOutfit.heldItem = dust;
            }
        }
        isExpired = days < 0;
    } else {
        isExpired = false;
    }

    // the bingo cards of the snow season (it starts in the year before January and February)
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    if (!weather::IsSnowCoverSeasonPart(time::GetSeasonPart(date))) {
        isExpired = true;
    }
    s32 year = date.year;
    if (date.month < 3) {
        year = year == 2012 ? 2050 : year - 1;
    }
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        if (!isExpired && player->specialMail.bingoCardYear == year) {
            continue;
        }
        TurnPocketItemsToDust(&player->inventory, item::KIND_BINGO_CARD, item::KIND_BINGO_CARD_DUST,
                              SvFgName::NAME_BINGO_CARD);
    }
}

// 0x002A77F8
void Func2A77F8()
{
    SvPlayer* player = GetGardenData()->players.Get(0);
    if (player != NULL && player->playerInfo.IsValid()) {
        SendMannequinLetters(&player->mannequins);
    }
}

namespace {
// (inline) the weed unit of the shared NPC info is cleared
inline void ClearSharedWeedUnit()
{
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    if (info != NULL) {
        info->unk_0x9F &= ~3;
        info->unk_0x9E = 0;
    }
}

// (inline) the flag of the town is cleared unless it is Weeding Day
inline void ClearTownFlagA6UnlessWeedingDay()
{
    if (!event::IsActive(event::EVENT_ID_WEEDING_DAY)) {
        GetGardenData()->townData.townFlags.unk_0xA_6 = 0;
    }
}

// (inline) the counter in the bits 0..2 of the weeding flags goes down by days (not below 0)
inline void CountDownWeedingDays(u8* flags, u32 days)
{
    for (u32 i = 0; i < days; i++) {
        if ((*flags & 7) != 0) {
            (*flags)--;
        }
    }
}
} // namespace

// (the weeding flags townData.weedingFlags: bits 0..2 a counter of days, 0x08 the weeding has started, 0x10 it was
// stopped, 0x20 it ends, 0x40 it has ended, 0x80 meaning unknown (set when the counter ran out, no event is near and
// dayInfo.unk_0xE is at least 50))
// 0x002A7220
void Func2A7220(u8* weedingFlags, s32 days, bool isWhilePlaying)
{
    u8* flags = weedingFlags;
    if (event::IsActive(event::EVENT_ID_WEEDING_DAY)) {
        GetGardenData()->townData.townFlags.unk_0xA_6 = 1;
    }
    if (days < 0) {
        const u8 old = *flags;
        *flags = 7;
        CountDownWeedingDays(flags, 7 - (old & 7));
        ClearSharedWeedUnit();
        ClearTownFlagA6UnlessWeedingDay();
        return;
    }
    if (days == 0) {
        if ((*flags & 0x10) == 0) {
            return;
        }
        const BsTimeBelWindow::State& state = BsTimeBelWindow::s_State;
        if (state.mode == BsTimeBelWindow::MODE_WEED && !state.isEnded) {
            return;
        }
        if (isWhilePlaying) {
            *flags = 7;
            ClearSharedWeedUnit();
            ClearTownFlagA6UnlessWeedingDay();
        } else if ((*flags & 0x08) != 0) {
            *flags = (*flags & ~0x08) | 0x40;
        }
        return;
    }

    ClearTownFlagA6UnlessWeedingDay();
    if (((*flags & 0x80) != 0 && (*flags & 0x20) == 0) || (*flags & 0x10) != 0) {
        *flags |= 7;
        ClearSharedWeedUnit();
    }
    *flags &= 7;
    if (static_cast<u32>(*flags & 7) <= static_cast<u32>(days)) {
        bool isFree = true;
        if (event::HasActiveEvent(true) ||
            IsEventInDays(event::EVENT_ID_WEEDING_DAY, *time::GetCurrentDate(), -1, 1, 1)) {
            isFree = false;
        }
        if (GetGardenPlus()->data.townData.dayInfo.unk_0xE >= 50 && isFree) {
            *flags |= 0x80;
            GetGardenData()->townData.townFlags.unk_0xA_6 = 1;
        }
    }
    if (days >= 7) {
        *flags &= ~7;
    } else {
        CountDownWeedingDays(flags, days);
    }
}

// 0x00A197D8
sead::CheckedArray<SvNpc, 4> g_UnknownA197D8;
// 0x00A22C38
sead::CheckedArray<s32, 4> g_UnknownA22C38;
// 0x00A22C48
sead::CheckedArray<s32, 4> g_UnknownA22C48;
// 0x009545F1
u8 g_Unknown9545F1;
// 0x001ADB80
void Func1ADB80()
{
    for (s32 i = 0; i < 4; i++) {
        g_UnknownA22C48[i] = -1;
        g_UnknownA197D8[i].ClearVillager();
        g_UnknownA22C38[i] = 0;
    }
    g_Unknown9545F1 = 0;
}
