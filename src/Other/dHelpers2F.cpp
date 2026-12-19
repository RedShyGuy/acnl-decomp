#include "Other/dHelpers2F.h"

#include <cstring>

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Item/item_Api.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dTownMailSend.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTown.h"
#include "Sv/dSvTownFlags.h"
#include "Sv/dSvTownTune.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/field_Extern.h"
#include "math/dRandom.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "script/dScriptExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// 0x00A85270
UnknownA85270 g_UnknownA85270;
// 0x00A83C58
NpcNmlRecord g_NpcNmlRecords[10];
// 0x00A84348
sead::CheckedArray<u16, 11> g_UnknownA84348;
// 0x00A84388
s32 g_UnknownA84388;
// 0x00A8439F
u8 g_UnknownA8439F;
// (a random value 0..12 of the villager manager, Func51DE78)
// 0x00A8438C
s32 g_UnknownA8438C;

// 0x002F77EC (name is ours)
SvMail::~SvMail()
{
    // (only the members are destroyed)
}

// 0x002FA3D8 (name is ours)
void InitFurnitureFlowerGenes(SvFgName* shirt)
{
    // (the items from the fifth one: SvNpc::furniture[0..13])
    for (u32 i = 5; i < 5 + 14; i++) {
        SvFgName item = shirt[i];
        item.InitFlowerGenes();
        shirt[i] = item;
    }
}

// 0x002FAE94 (name is ours)
void Func2FAE94(u32* word, u32 value)
{
    *word = value;
}

// 0x002FAECC (name is ours)
SvFgBlock* Func2FAECC(SvTownMap* map, s32 x, s32 z)
{
    if (static_cast<u32>(x) < 5 && static_cast<u32>(z) < 4) {
        return &map->townItems[z * 5 + x];
    }
    return NULL;
}

// 0x002FAF70 (name is ours)
void SvTownFlags::SetUnk_0xF_7(u32 value)
{
    unk_0xF_7 = value != 0;
}

namespace time {
// 0x002FB354 (name is ours)
bool SvTimeIsValid(const SvTime* time)
{
    s64 value;
    std::memcpy(&value, time, sizeof(value));
    return value != SvTime::NONE;
}

// 0x002FB3C8 (name is ours)
nn::fnd::DateTimeParameters SvTimeToParameters(const SvTime* time)
{
    s64 value;
    std::memcpy(&value, time, sizeof(value));
    nn::fnd::DateTimeParameters date = GetFirstDate();
    if (value != SvTime::NONE && value != 0) {
        date = ToParameters(value);
    }
    return date;
}
} // namespace time

// 0x002FB6DC (name is ours)
bool Func2FB6DC(nn::fnd::DateTimeParameters date, nn::fnd::DateTimeParameters other)
{
    return time::ToTime(date) >= time::ToTime(other);
}

// 0x002FB98C (name is ours)
void SvTownFlags::SetEarlyBirdOrdinance(u32 value)
{
    earlyBirdOrdinance = value != 0;
}

// 0x002FB9A4 (name is ours)
void SvTownFlags::SetNightOwlOrdinance(u32 value)
{
    nightOwlOrdinance = value != 0;
}

// 0x002FB9BC (name is ours)
void SvTownFlags::SetBellBoomOrdinance(u32 value)
{
    bellBoomOrdinance = value != 0;
}

// 0x002FB9D4 (name is ours)
void SvTownFlags::SetBeautifulOrdinance(u32 value)
{
    beautifulOrdinance = value != 0;
}

// 0x002FBA30 (name is ours)
bool IsDayChangeWhilePlaying()
{
    return g_IsDayChangeWhilePlaying;
}

// 0x002FBF54 (name is ours)
void SvTownFlags::SetUnk_0xB_0(u32 value)
{
    unk_0xB_0 = value != 0;
}

// 0x002FBF98 (name is ours)
void SvTownFlags::SetUnk_0xB_4(u32 value)
{
    unk_0xB_4 = value != 0;
}

// 0x002FC01C (name is ours)
void SvTownFlags::SetUnk_0xD_7(u32 value)
{
    unk_0xD_7 = value != 0;
}

// 0x002FC034 (name is ours)
void SvTownFlags::SetUnk_0xE_0(u32 value)
{
    unk_0xE_0 = value != 0;
}

// 0x002FC0D0 (name is ours)
UnknownA85270* Func2FC0D0()
{
    return &g_UnknownA85270;
}

// 0x002FC0DC (name is ours)
void Func2FC0DC(UnknownA85270* object)
{
    object->isSaharahWaiting = 0;
    object->isSaharahRedecorating = 0;
    object->isSaharahInHouse = 0;
    for (u32 i = 0; i < sizeof(object->unk_0x4); i++) {
        object->unk_0x4[i] = 0;
    }
    object->unk_0xA = 0;
    for (u32 i = 0; i < sizeof(object->unk_0xC); i++) {
        object->unk_0xC[i] = 0;
    }
    object->bingoDrawnIndex = 0xFF;
    object->isBingoNumberDrawn = 0;
    object->unk_0x13 = 0;
    object->isLyleVipAsked = 0;
    object->isMaikoFollowing = 0;
    ClearPersonalId(&object->unk_0x16);
    object->unk_0x44 = 0xFF;
    object->unk_0x48 = -1;
    object->unk_0x4C = -1;
}

// 0x002FC2EC (name is ours)
s32 Func2FC2EC(s32 max)
{
    return static_cast<s32>(g_DayRandom.GetF32() * max);
}

// 0x002FC32C (name is ours)
void Func2FC32C(SvFgNameSet* set)
{
    SetupFgNameSet(set, item::GROUP_WALL_FURNITURE);
}

// 0x002FC334 (name is ours)
void SetupFgNameSet(SvFgNameSet* set, s32 group)
{
    if (group == SvFgNameSet::PICK_RANK_0_TO_2) {
        set->AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_0, false, false);
        set->AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_1, false, false);
        set->AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_2, false, false);
        set->AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_0, false, false);
        set->AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_1, false, false);
        set->AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_2, false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_0, false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_1, false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_2, false, false);
        return;
    }
    if (group == SvFgNameSet::PICK_RANDOM_RANK_0_TO_2) {
        switch (GetRandom(3)) {
        case 0:
            set->AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_0, false, false);
            set->AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_0, false, false);
            set->AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_0, false, false);
            break;
        case 1:
            set->AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_1, false, false);
            set->AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_1, false, false);
            set->AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_1, false, false);
            break;
        case 2:
            set->AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_2, false, false);
            set->AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_2, false, false);
            set->AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_2, false, false);
            break;
        }
        return;
    }
    if (group == SvFgNameSet::PICK_BY_SHARE || group == SvFgNameSet::PICK_BY_SHARE_NOT_RAREST) {
        set->AddOfKind(item::KIND_DUMMY_WALL, group, false, false);
        set->AddOfKind(item::KIND_CARPET, group, false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, group, false, false);
        return;
    }
    const SvTownDataUnkEE28 ranks(GetGardenData()->townData.unk_0xEE28);
    if (group == SvFgNameSet::PICK_RANK_0) {
        set->AddOfKind(item::KIND_DUMMY_WALL, ranks.GetGroupOfRank0(item::KIND_DUMMY_WALL), false, false);
        set->AddOfKind(item::KIND_CARPET, ranks.GetGroupOfRank0(item::KIND_CARPET), false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, ranks.GetGroupOfRank0(item::KIND_DUMMY_FTR), false, false);
    } else if (group == SvFgNameSet::PICK_RANK_1) {
        set->AddOfKind(item::KIND_DUMMY_WALL, ranks.GetGroupOfRank1(item::KIND_DUMMY_WALL), false, false);
        set->AddOfKind(item::KIND_CARPET, ranks.GetGroupOfRank1(item::KIND_CARPET), false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, ranks.GetGroupOfRank1(item::KIND_DUMMY_FTR), false, false);
    } else if (group == SvFgNameSet::PICK_RANK_2) {
        set->AddOfKind(item::KIND_DUMMY_WALL, ranks.GetGroupOfRank2(item::KIND_DUMMY_WALL), false, false);
        set->AddOfKind(item::KIND_CARPET, ranks.GetGroupOfRank2(item::KIND_CARPET), false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, ranks.GetGroupOfRank2(item::KIND_DUMMY_FTR), false, false);
    } else if (group == SvFgNameSet::PICK_RANK_3) {
        set->AddOfKind(item::KIND_DUMMY_WALL, ranks.GetGroupOfRank3(item::KIND_DUMMY_WALL), false, false);
        set->AddOfKind(item::KIND_CARPET, ranks.GetGroupOfRank3(item::KIND_CARPET), false, false);
        set->AddOfKind(item::KIND_DUMMY_FTR, ranks.GetGroupOfRank3(item::KIND_DUMMY_FTR), false, false);
    } else {
        // all items of the group (outside of a Japanese town without the items only for Japan)
        const SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
        const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
        const bool isJapan = (GetGardenData()->townData.region >> 4) == 0;
        for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
            u32 entryGroup = entry->group;
            if (entryGroup >= item::GROUP_NUM) {
                entryGroup = 0;
            }
            if (entryGroup == static_cast<u32>(group) && (isJapan || !(entry->unk_0x1B[0] & 1))) {
                set->SetBit(i);
            }
        }
    }
}

// 0x002FC8A4 (name is ours)
void Func2FC8A4(SvNooksHomesShop* shop, const SvFgName* item)
{
    if (item->IsEmpty()) {
        return;
    }
    switch (item->GetKind()) {
    case item::KIND_HOUSE_POST:
        shop->items[4] = *item;
        break;
    case item::KIND_HOUSE_CIRCLE_DOOR:
        shop->items[6] = *item;
        break;
    case item::KIND_HOUSE_RECTANGLE_DOOR:
        shop->items[5] = *item;
        break;
    case item::KIND_HOUSE_ROOF:
        shop->items[1] = *item;
        break;
    case item::KIND_HOUSE_FENCE:
        shop->items[3] = *item;
        break;
    case item::KIND_HOUSE_WALL:
        shop->items[2] = *item;
        break;
    case item::KIND_HOUSE_MAT:
        shop->items[0] = *item;
        break;
    case item::KIND_HOUSE_MODEL:
        shop->items[7] = *item;
        break;
    default:
        break;
    }
}

// 0x002FC9B8 (name is ours)
SvFgName GetNpcUmbrella(const SvNpc* npc)
{
    return npc->umbrella;
}

// 0x002FCFF4 (name is ours)
void SvFgName::SetName(u16 name)
{
    id = (id & 0x8000) | (name & 0x7FFF);
}

namespace event {
// 0x002FD3E4 (name is ours)
bool IsNotBefore(nn::fnd::DateTimeParameters a, nn::fnd::DateTimeParameters b)
{
    if (a.year != b.year) {
        return a.year >= b.year;
    }
    if (a.month != b.month) {
        return a.month >= b.month;
    }
    return a.day >= b.day;
}

// 0x002FD5E8 (name is ours)
nn::fnd::DateTimeParameters MakeDateTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second,
                                         s32 milliSecond)
{
    return nn::fnd::DateTime(year, month, day, hour, minute, second, milliSecond).GetParameters();
}
} // namespace event

namespace time {
// 0x002FD4D8 (name is ours)
s32 Func2FD4D8(const nn::fnd::DateTimeParameters* a, const nn::fnd::DateTimeParameters* b, bool flag)
{
    nn::fnd::DateTime dateTimeA = nn::fnd::DateTime::FromParameters(*a);
    nn::fnd::DateTime dateTimeB = nn::fnd::DateTime::FromParameters(*b);
    if (flag && (s_State.flags & FLAG_BEFORE_FIRST_DAY) != 0 && dateTimeA < dateTimeB) {
        dateTimeA += nn::fnd::TimeSpan::FromNanoSeconds(s_State.yearsSpan);
    }
    // the days (the nanoseconds divided by 86400 * 10^9)
    return (dateTimeA - dateTimeB).DivideNanoSeconds(0x683FFF6F48F948E3LL, 45);
}
} // namespace time

// 0x002FE4A0 (name is ours)
NpcNmlRecord* Func2FE4A0(s32 index)
{
    if (static_cast<u32>(index) < 10) {
        return &g_NpcNmlRecords[index];
    }
    return NULL;
}

// 0x002FE4C0 (name is ours)
bool Func2FE4C0(const SvNpc* npc)
{
    return npc->npc.villagerId < 0x18F && npc->npc.villagerPersonality < 8 && npc->npc.townData2.IsValid() &&
           npc->npc.townData1.IsValid();
}

// 0x002FE510 (name is ours)
u32 Func2FE510(const void* npc)
{
    const u32 personality = static_cast<const SvNpcRef*>(npc)->villagerPersonality;
    if (personality >= 8) {
        return 0;
    }
    return personality;
}

// 0x002FE520 (name is ours)
void Func2FE520(s32 index)
{
    g_UnknownA84388 = index;
}

namespace item {
// 0x002FE6CC (name is ours)
bool IsMoney(const SvFgName& item)
{
    const ParamItemEntry* entry = GetParamItemEntry(item);
    if (entry == NULL) {
        return false;
    }
    // (the kind without the default of GetKind: a kind from KIND_END on is no money)
    return entry->kind < KIND_END && entry->kind == KIND_MONEY;
}
} // namespace item

// 0x002FE6FC (name is ours)
SvFgName* SvTownDayInfo::GetTownFruit()
{
    return &townFruit;
}

// 0x002FE704 (name is ours)
bool Func2FE704(const SvFgName* a, const SvFgName* b)
{
    return (a->id & 0x7FFF) == (b->id & 0x7FFF);
}

// 0x002FE724 (name is ours)
s32 SvFgName::GetPerfectFruitCount() const
{
    if (!Func76BFA4()) {
        return 0;
    }
    if (flags & 8) {
        return 3;
    }
    return (flags & 0x388) != 0 ? 1 : 0;
}

namespace {
// (inline) a census value plus value, kept in [0, max]
DECOMP_ALWAYS_INLINE u32 AddCapped(u32 value, s32 add, u32 max)
{
    const s64 sum = static_cast<s64>(static_cast<s32>(value)) + add;
    if (sum < 0) {
        return 0;
    }
    if (sum > static_cast<s64>(max)) {
        return max;
    }
    return static_cast<u32>(sum);
}
} // namespace

// 0x002FE758 (name is ours)
void SvCensus::AddPerfectFruitGrownTotal(s32 value)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return;
    }
    perfectFruitGrown.totalPlayerStat = AddCapped(perfectFruitGrown.totalPlayerStat, value, CENSUS_COUNT_MAX);
}

// 0x002FE7A8 (name is ours)
void SvCensus::AddFruitGrownTotal(s32 value)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return;
    }
    fruitGrown.totalPlayerStat = AddCapped(fruitGrown.totalPlayerStat, value, CENSUS_COUNT_MAX);
}

// 0x002FE7F8 (name is ours)
void SvCensus::AddFruitsGrownOnTheBeachTotal(s32 value)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return;
    }
    fruitsGrownOnTheBeach.totalPlayerStat = AddCapped(fruitsGrownOnTheBeach.totalPlayerStat, value, CENSUS_COUNT_MAX);
}

// 0x002FE848 (name is ours)
bool Func2FE848(s32 x, s32 z, FieldName field)
{
    if (FdInfo::GetAttribute(x, z - 1, field) == FIELD_ATTRIBUTE_UNKNOWN_03 ||
        FdInfo::GetAttribute(x, z - 2, field) == FIELD_ATTRIBUTE_UNKNOWN_03) {
        return false;
    }
    if (FdInfo::GetAttribute(x, z - 1, field) == FIELD_ATTRIBUTE_UNKNOWN_03 ||
        FdInfo::GetAttribute(x, z - 2, field) == FIELD_ATTRIBUTE_UNKNOWN_03) {
        return false;
    }
    return GetAttribute95EB3C(FdInfo::GetAttribute(x, z, field)) == 0;
}

// 0x002FEBC4 (name is ours)
bool IsSamePersonalId(const SvPersonalId* id, const SvPersonalId* other)
{
    return id->playerData.pid == other->playerData.pid &&
           (id->playerData.gender & 1) == (other->playerData.gender & 1) &&
           IsSamePlayerName(id->playerData.playerName, other->playerData.playerName) &&
           id->townData.tid == other->townData.tid && id->townData.region == other->townData.region &&
           std::memcmp(id->townData.dataTownName, other->townData.dataTownName, sizeof(id->townData.dataTownName)) == 0;
}

// 0x002FED0C (name is ours)
bool RemoveFgName(SvFgNameSet* set, const SvFgName* name)
{
    if (set->Count() <= 1) {
        return false;
    }
    return set->Reset(*name);
}

// 0x002FED5C (name is ours)
SvFgName PickFgName(SvFgNameSet* set)
{
    const u32 count = Func302FC0(set);
    if (count != 0) {
        return SvFgName(static_cast<SvFgName::ID>(set->GetNthBit(GetRandom(count)) + SvFgName::USUAL_BEGIN));
    }
    return SvFgName::s_Empty;
}

// 0x002FF2AC (name is ours)
SvMail::SvMail()
{
    Clear();
}

// 0x002FF34C (name is ours)
void SvMail::Clear()
{
    receiver = SvMailPerson();
    sender = SvMailPerson();
    std::memset(header, 0, sizeof(header));
    std::memset(body, 0, sizeof(body));
    std::memset(signature, 0, sizeof(signature));
    receiverNameIndent = 0;
    paperId = 0;
    letterFlag = 0;
    stringIdOfSender = 0;
    letterType = 0;
    attachedItem = SvFgName::s_Empty;
    InitTownTune(reinterpret_cast<u8*>(melody.data));
}

// 0x002FF418 (name is ours)
bool SvMail::Func2FF418(u32 a, u32 b, u8* result)
{
    // (result gets the kind: 3, or 1 / 2 when the letter could not be sent)
    bool isSent = true;
    u8 kind = 3;
    switch (a) {
    case 0:
        isSent = DeliverLetter(this);
        break;
    case 1:
        if (!(isSent = DeliverLetter(this)) && !(isSent = AddLetterToPool(this))) {
            kind = 1;
        }
        break;
    case 2:
        isSent = AddLetterToPool(this);
        break;
    case 3:
        if (!(isSent = DeliverLetter(this)) && !(isSent = AddLetterToPool(this))) {
            kind = 2;
        }
        break;
    case 4: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        if (Func71E954(player->letters) >= 0) {
            AddMailboxLetter(player->letters, this);
            break;
        }
        if (!(isSent = DeliverLetter(this))) {
            kind = 2;
        }
        break;
    }
    case 5:
        if (!(isSent = DeliverLetter(this))) {
            isSent = AddLetterToPool(this);
        }
        break;
    case 6:
        if (b == 1) {
            if (!(isSent = DeliverLetter(this))) {
                isSent = AddLetterToPool(this);
            }
        } else if (b == 0) {
            if (!(isSent = AddLetterToPool(this))) {
                kind = 1;
            }
        }
        break;
    case 7:
        if (!(isSent = AddLetterToPool(this))) {
            kind = 2;
        }
        break;
    case 8:
        if (!(isSent = DeliverLetter(this))) {
            kind = 2;
        }
        break;
    }
    if (result != NULL) {
        *result = kind;
    }
    return isSent;
}

// 0x002FF5E8 (name is ours)
bool IsGrownFruitTree(const SvFgName* item)
{
    const u32 name = item->id & 0x7FFF;
    return name == SvFgName::NAME_APPLE_TREE || name == SvFgName::NAME_ORANGE_TREE ||
           name == SvFgName::NAME_PEAR_TREE || name == SvFgName::NAME_PEACHES_TREE ||
           name == SvFgName::NAME_CHERRY_TREE || name == SvFgName::NAME_DURIAN_TREE ||
           name == SvFgName::NAME_LEMON_TREE || name == SvFgName::NAME_MANGO_TREE ||
           name == SvFgName::NAME_LYCHEE_TREE || name == SvFgName::NAME_PERSIMMONS_TREE;
}

// 0x002FF638 (name is ours; a nop that falls into GetRandom)
u32 Func2FF638(u32 max)
{
    return GetRandom(max);
}

// 0x002FF63C (name is ours)
u32 GetRandom(u32 max)
{
    return static_cast<s32>(math::g_Random.GetF32() * static_cast<s32>(max));
}

// 0x002FF70C (name is ours)
bool Func2FF70C(SvPlayerData* players, const SvPlayerId* player)
{
    return players->Find(player) != NULL;
}
