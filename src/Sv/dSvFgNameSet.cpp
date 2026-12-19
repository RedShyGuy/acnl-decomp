#include "Sv/dSvFgNameSet.h"

#include <cstring>
#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Item/item_Api.h"
#include "Other/dCatalogList.h"
#include "field/field_Extern.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"

// The filters of the sets of item names (the code from 0x006F10C8, the constructor and copies in the shared code;
// all names are ours).

// 0x002FC318 (name is ours)
SvFgNameSet::SvFgNameSet()
{
    Clear();
}

// 0x0024ABA8 (folded)
DECOMP_NOINLINE void SvFgNameSet::Clear()
{
    std::memset(bits, 0, sizeof(bits));
}

// 0x0024ABF8 (folded)
DECOMP_NOINLINE bool SvFgNameSet::Reset(const SvFgName& item)
{
    const s32 index = item.GetIndex();
    if (index < 0 || static_cast<u32>(index >> 5) >= WORD_NUM) {
        return false;
    }
    bits[index >> 5] &= ~(1u << (index & 31));
    return true;
}

// 0x007713FC (name is ours)
DECOMP_NOINLINE s32 SvFgNameSet::GetNthBit(u32 n) const
{
    u32 count = 0;
    for (u32 i = 0; i < WORD_NUM; i++) {
        s32 index = i << 5;
        for (u32 word = bits[i]; word != 0; word >>= 1) {
            if (word & 1) {
                if (count == n) {
                    return index;
                }
                count++;
            }
            index++;
        }
    }
    return -1;
}

// 0x00771454 (name is ours)
DECOMP_NOINLINE bool SvFgNameSet::IsSet(const SvFgName& item) const
{
    const s32 index = item.GetIndex();
    if (index < 0 || static_cast<u32>(index >> 5) >= WORD_NUM) {
        return false;
    }
    return (bits[index >> 5] >> (index & 31)) & 1;
}

// 0x006F10C8 (name is ours)
bool SvFgNameSet::KeepUnlocked(const SvPlayer* player)
{
    const s32 kept = PickRandomIndex();
    if (player == NULL) {
        player = SvGetCurrentPlayer();
        if (player == NULL) {
            return false;
        }
    }
    const SvPlayerUnlockedItems unlocked = player->unlockedItems;
    for (u32 i = 0; i < WORD_NUM; i++) {
        bits[i] &= unlocked.bits[i];
    }
    return KeepIfEmpty(kept);
}

// 0x006F128C (name is ours)
bool SvFgNameSet::RemoveUnlocked(const SvPlayer* player)
{
    const s32 kept = PickRandomIndex();
    if (player == NULL) {
        player = SvGetCurrentPlayer();
        if (player == NULL) {
            return false;
        }
    }
    const SvPlayerUnlockedItems unlocked = player->unlockedItems;
    for (u32 i = 0; i < WORD_NUM; i++) {
        bits[i] &= ~unlocked.bits[i];
    }
    return KeepIfEmpty(kept);
}

// 0x006F1450 (name is ours)
void SvFgNameSet::AddFurnitureOfType(u32 type)
{
    const ItemNameRange* range = Func5360A8(item::KIND_DUMMY_FTR);
    const u16 first = range->first;
    const u32 count = range->count;
    SvFgName name(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(name);
    const bool isJapan = (GetGardenData()->townData.region >> 4) == 0;
    for (u32 i = 0; i < count; i++, entry++) {
        u32 entryType = entry->type & 0xF;
        if (entryType >= 14) {
            entryType = 0;
        }
        if (entryType == type && (isJapan || !(entry->unk_0x1B[0] & 1))) {
            const u32 id = first + i;
            if (id < SvFgName::USUAL_BEGIN + SvFgName::USUAL_COUNT) {
                const u32 index = id - SvFgName::USUAL_BEGIN;
                bits[index >> 5] |= 1u << (index & 31);
            }
        }
    }
}

// 0x006F1524 (name is ours)
bool SvFgNameSet::KeepFgKind(u32 fgKind)
{
    const s32 kept = PickRandomIndex();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++) {
        SvFgName name(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN + i));
        if (Func768A60(&name, &name) && name.GetFgKind() != fgKind) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// The filters and fillers from 0x006F1658 (all names are ours).

// 0x007493B4 (name is ours)
s32 item::GetPriceOfEntry(const ParamItemEntry* entry)
{
    return entry->price * entry->priceMultiplier;
}

// 0x007493DC (name is ours)
u32 item::GetSeriesOfEntry(const ParamItemEntry* entry)
{
    const u32 series = entry->series;
    return series < SERIES_NUM ? series : 0;
}

namespace {

// (inline in the original) the group of an item entry (values from item::GROUP_NUM on count as 0)
DECOMP_ALWAYS_INLINE u32 GetGroupOfEntry(const item::ParamItemEntry* entry)
{
    const u32 group = entry->group;
    return group < item::GROUP_NUM ? group : 0;
}

// (inline in the original) whether an item may be added in the town: everything in a Japanese town (or with isAnyRegion),
// elsewhere not the items only for Japan (bit 0 of ParamItemEntry::unk_0x1B[0])
DECOMP_ALWAYS_INLINE bool IsAllowedIn(const item::ParamItemEntry* entry, bool isJapan)
{
    return isJapan || !(entry->unk_0x1B[0] & 1);
}

// (inline in the original) whether the town is a Japanese one (the high four bits of SvTownData::region)
DECOMP_ALWAYS_INLINE bool IsJapaneseTown()
{
    return (GetGardenData()->townData.region >> 4) == 0;
}

// (inline in the original) the same, or always with isAnyRegion
DECOMP_ALWAYS_INLINE bool IsJapaneseTownOrAny(bool isAnyRegion)
{
    return isAnyRegion || (GetGardenData()->townData.region >> 4) == 0;
}

} // namespace

inline void SvFgNameSet::AddNameByShare(u32 group, u32 name, u32 share0, u32 share1, u32 share2, u32 share3)
{
    if (group == item::GROUP_TOWN_0) {
        if (GetRandom(100) < share0) {
            AddName(name);
        }
    } else if (group == item::GROUP_TOWN_1) {
        if (GetRandom(100) < share1) {
            AddName(name);
        }
    } else if (group == item::GROUP_TOWN_2) {
        if (GetRandom(100) < share2) {
            AddName(name);
        }
    } else if (group == item::GROUP_TOWN_3) {
        if (GetRandom(100) < share3) {
            AddName(name);
        }
    }
}

// 0x006F1658 (name is ours)
bool SvFgNameSet::KeepPriceAtLeast(u32 price)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        if (static_cast<u32>(item::GetPriceOfEntry(entry)) < price) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F178C (name is ours)
void SvFgNameSet::AddFurnitureOfTownGroup(u32 pick)
{
    AddFurnitureOfTownGroup(pick, false);
}

// 0x006F1794 (name is ours)
void SvFgNameSet::AddFurnitureOfTownGroup(u32 pick, bool isFunc7491EC)
{
    const ItemNameRange* range = Func5360A8(item::KIND_DUMMY_FTR);
    const u16 first = range->first;
    const u32 count = range->count;
    SvFgName firstName(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(firstName);
    const bool isJapan = IsJapaneseTown();
    const SvTownDataUnkEE28 ranks(GetGardenData()->townData.unk_0xEE28);
    const u32 share0 = ranks.GetShareOfGroup0(item::KIND_DUMMY_FTR);
    const u32 share1 = ranks.GetShareOfGroup1(item::KIND_DUMMY_FTR);
    const u32 share2 = ranks.GetShareOfGroup2(item::KIND_DUMMY_FTR);
    const u32 share3 = ranks.GetShareOfGroup3(item::KIND_DUMMY_FTR);

    if (pick == PICK_BY_SHARE_NOT_RAREST) {
        const u32 rarest = ranks.GetGroupOfRank3(item::KIND_DUMMY_FTR);
        for (u32 i = 0; i < count; i++, entry++) {
            if (Func7491EC(entry) != isFunc7491EC) {
                continue;
            }
            if (GetGroupOfEntry(entry) == rarest) {
                continue;
            }
            if (!IsAllowedIn(entry, isJapan)) {
                continue;
            }
            AddNameByShare(entry->group, first + i, share0, share1, share2, share3);
        }
        // without items of the shares: the furniture of the most common group, then the first piece of furniture
        // (both test the region with the entry after the last one, as in the original)
        if (Count() == 0) {
            const item::ParamItemEntry* other = item::GetParamItemEntry(firstName);
            if (other != NULL) {
                const u32 common = ranks.GetGroupOfRank0(item::KIND_DUMMY_FTR);
                for (u32 i = 0; i < count; i++, other++) {
                    if (Func7491EC(other) == isFunc7491EC && GetGroupOfEntry(other) == common &&
                        IsAllowedIn(entry, isJapan)) {
                        AddName(first + i);
                    }
                }
            }
            if (Count() == 0) {
                other = item::GetParamItemEntry(firstName);
                if (other != NULL && count != 0 && Func7491EC(other) == isFunc7491EC && IsAllowedIn(entry, isJapan)) {
                    AddName(first);
                }
            }
        }
        return;
    }
    if (pick == PICK_BY_SHARE) {
        for (u32 i = 0; i < count; i++, entry++) {
            if (Func7491EC(entry) != isFunc7491EC) {
                continue;
            }
            if (!IsAllowedIn(entry, isJapan)) {
                continue;
            }
            AddNameByShare(entry->group, first + i, share0, share1, share2, share3);
        }
        // without items of the shares: the furniture of the most common group, then the first piece of furniture
        // (both test the region with the entry after the last one, as in the original)
        if (Count() == 0) {
            const item::ParamItemEntry* other = item::GetParamItemEntry(firstName);
            if (other != NULL) {
                const u32 common = ranks.GetGroupOfRank0(item::KIND_DUMMY_FTR);
                for (u32 i = 0; i < count; i++, other++) {
                    if (Func7491EC(other) == isFunc7491EC && GetGroupOfEntry(other) == common &&
                        IsAllowedIn(entry, isJapan)) {
                        AddName(first + i);
                    }
                }
            }
            if (Count() == 0) {
                other = item::GetParamItemEntry(firstName);
                if (other != NULL && count != 0 && Func7491EC(other) == isFunc7491EC && IsAllowedIn(entry, isJapan)) {
                    AddName(first);
                }
            }
        }
        return;
    }

    u32 group;
    if (pick == PICK_RANK_0) {
        group = ranks.GetGroupOfRank0(item::KIND_DUMMY_FTR);
    } else if (pick == PICK_RANK_1) {
        group = ranks.GetGroupOfRank1(item::KIND_DUMMY_FTR);
    } else if (pick == PICK_RANK_2) {
        group = ranks.GetGroupOfRank2(item::KIND_DUMMY_FTR);
    } else if (pick == PICK_RANK_3) {
        group = ranks.GetGroupOfRank3(item::KIND_DUMMY_FTR);
    } else {
        group = pick;
    }
    for (u32 i = 0; i < count; i++, entry++) {
        if (Func7491EC(entry) == isFunc7491EC && GetGroupOfEntry(entry) == group && IsAllowedIn(entry, isJapan)) {
            AddName(first + i);
        }
    }
    if (Count() == 0) {
        const item::ParamItemEntry* other = item::GetParamItemEntry(firstName);
        if (other != NULL) {
            for (u32 i = 0; i < count; i++, other++) {
                if (Func7491EC(other) == isFunc7491EC && IsAllowedIn(other, isJapan)) {
                    AddName(first + i);
                }
            }
        }
    }
}

// 0x006F2000 (name is ours)
void SvFgNameSet::AddCreaturesOfToday(u32 kind)
{
    const ItemNameRange* range = Func5360A8(kind);
    const u16 first = range->first;
    const u32 count = range->count;
    u16 id = first;
    if (kind != item::KIND_INSECT) {
        for (u32 i = 0; i < count; i++, id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            if (BsFishFieldMgr::IsFishOfToday(name)) {
                AddName(first + i);
            }
        }
    } else {
        for (u32 i = 0; i < count; i++, id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            if (BsInsectFieldMgr::IsInsectOfToday(name)) {
                AddName(first + i);
            }
        }
    }
}

// 0x006F2114 (name is ours)
bool SvFgNameSet::AddOfKindByShare(u32 kind, u32 pick, bool isAnyRegion)
{
    const ItemNameRange* range = Func5360A8(kind);
    const u16 first = range->first;
    const u32 count = range->count;
    SvFgName firstName(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(firstName);
    const bool isJapan = IsJapaneseTownOrAny(isAnyRegion);
    const SvTownDataUnkEE28 ranks(GetGardenData()->townData.unk_0xEE28);
    const u32 share0 = ranks.GetShareOfGroup0(kind);
    const u32 share1 = ranks.GetShareOfGroup1(kind);
    const u32 share2 = ranks.GetShareOfGroup2(kind);
    const u32 share3 = ranks.GetShareOfGroup3(kind);

    if (pick == PICK_BY_SHARE_NOT_RAREST) {
        const u32 rarest = ranks.GetGroupOfRank3(kind);
        for (u32 i = 0; i < count; i++, entry++) {
            if (GetGroupOfEntry(entry) == rarest) {
                continue;
            }
            if (IsAllowedIn(entry, isJapan)) {
                AddNameByShare(entry->group, first + i, share0, share1, share2, share3);
            }
        }
    } else {
        for (u32 i = 0; i < count; i++, entry++) {
            if (IsAllowedIn(entry, isJapan)) {
                AddNameByShare(entry->group, first + i, share0, share1, share2, share3);
            }
        }
    }
    if (Count() != 0) {
        return true;
    }

    // otherwise the most common group, then the first allowed item
    AddOfKind(kind, ranks.GetGroupOfRank0(kind), isAnyRegion);
    if (Count() == 0) {
        const item::ParamItemEntry* other = item::GetParamItemEntry(firstName);
        if (other != NULL) {
            for (u32 i = 0; i < count; i++, other++) {
                if (IsAllowedIn(other, isJapan)) {
                    AddName(first + i);
                    break;
                }
            }
        }
    }
    return false;
}

// 0x006F266C (name is ours)
bool SvFgNameSet::KeepPriceBelow(u32 price)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        if (static_cast<u32>(item::GetPriceOfEntry(entry)) >= price) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F2798 (name is ours)
void SvFgNameSet::AddOfClothesType(u32 type)
{
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryType = entry->unk_0x12[4] >> 4;
        if (entryType >= 15) {
            entryType = 0;
        }
        if (entryType == type && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x006F284C (name is ours)
bool SvFgNameSet::AddFishOfToday(u32 group)
{
    const ItemNameRange* range = Func5360A8(item::KIND_FISH);
    const u16 first = range->first;
    const u32 count = range->count;
    u16 id = first;
    if (group != 3) {
        for (u32 i = 0; i < count; i++, id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            if (BsFishFieldMgr::IsFishOfToday(name) && Func76A30C(&name) == group) {
                AddName(first + i);
            }
        }
    } else {
        for (u32 i = 0; i < count; i++, id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            if (BsFishFieldMgr::IsFishOfToday(name)) {
                AddName(first + i);
            }
        }
    }
    return Count() != 0;
}

// 0x006F29B0 (name is ours)
void SvFgNameSet::AddOfClothesSex(u32 sex)
{
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entrySex = entry->inventoryActionFlags & 3;
        if (entrySex >= 3) {
            entrySex = 0;
        }
        if (entrySex == sex && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x006F2A64 (name is ours)
void SvFgNameSet::AddInteriorOfPick(u32 pick, bool isWithoutFunc749288, bool isFurniture, bool isWall, bool isCarpet)
{
    if (isFurniture) {
        AddOfKind(item::KIND_DUMMY_FTR, pick, isWithoutFunc749288, false);
    }
    if (isWall) {
        AddOfKind(item::KIND_DUMMY_WALL, pick, isWithoutFunc749288, false);
    }
    if (isCarpet) {
        AddOfKind(item::KIND_CARPET, pick, isWithoutFunc749288, false);
    }
}

// 0x006F2ADC (name is ours)
bool SvFgNameSet::KeepClothesSex(u32 sex)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entrySex = entry->inventoryActionFlags & 3;
        if (entrySex >= 3) {
            entrySex = 0;
        }
        if (entrySex != sex) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F2C14 (name is ours)
void SvFgNameSet::AddOfClothesPattern(u32 pattern)
{
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryPattern = entry->unk_0x12[4] & 0xF;
        if (entryPattern >= 10) {
            entryPattern = 0;
        }
        if (entryPattern == pattern && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x006F2CC8 (name is ours)
bool SvFgNameSet::AddInsectsOfToday(u32 group)
{
    const ItemNameRange* range = Func5360A8(item::KIND_INSECT);
    const u16 first = range->first;
    const u32 count = range->count;
    u16 id = first;
    if (group != 6) {
        for (u32 i = 0; i < count; i++, id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            if (BsInsectFieldMgr::IsInsectOfToday(name) && Func76ABE0(&name) == group) {
                AddName(first + i);
            }
        }
    } else {
        for (u32 i = 0; i < count; i++, id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            if (BsInsectFieldMgr::IsInsectOfToday(name)) {
                AddName(first + i);
            }
        }
    }
    return Count() != 0;
}

// 0x006F2E2C (name is ours)
bool SvFgNameSet::KeepClothesPattern(u32 pattern)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryPattern = entry->unk_0x12[4] & 0xF;
        if (entryPattern >= 10) {
            entryPattern = 0;
        }
        if (entryPattern != pattern) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F2F64 (name is ours)
void SvFgNameSet::AddOfClothesTypeAndGroup(u32 type, u32 group)
{
    if (group < 9) {
        return;
    }
    if (group == item::GROUP_TOWN_0 || group == item::GROUP_TOWN_1) {
        return;
    }
    if (group == item::GROUP_TOWN_2 || group == item::GROUP_TOWN_3) {
        return;
    }
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        const u32 entryType = (entry->unk_0x12[4] >> 4) < 15 ? entry->unk_0x12[4] >> 4 : 0;
        if (entryType == type && GetGroupOfEntry(entry) == group && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x006F3054 (name is ours)
bool SvFgNameSet::KeepFunc749288(bool isRemove)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        if (isRemove) {
            if (Func749288(entry)) {
                ResetBit(i);
            }
        } else {
            if (!Func749288(entry)) {
                ResetBit(i);
            }
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F31C4 (name is ours)
void SvFgNameSet::AddOfCategory(u32 category)
{
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryCategory = entry->shape >> 4;
        if (entryCategory >= 13) {
            entryCategory = 0;
        }
        if (entryCategory == category && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x006F3278 (name is ours)
bool SvFgNameSet::KeepFlag4WithoutFlag7()
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        const u8 flags = entry->unk_0x1B[1];
        if (!(flags & 0x10) || (flags & 0x80)) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F33A8 (name is ours)
void SvFgNameSet::AddAllCategories()
{
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryCategory = entry->shape >> 4;
        if (entryCategory >= 13) {
            entryCategory = 0;
        }
        if (entryCategory != 0 && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x002FECF8 (name is ours)
void SvFgNameSet::AddOfKind(u32 kind, u32 pick, bool isAnyRegion)
{
    AddOfKind(kind, pick, false, isAnyRegion);
}

// 0x006F3458 (name is ours)
void SvFgNameSet::AddOfKind(u32 kind, u32 pick, bool isWithoutFunc749288, bool isAnyRegion)
{
    if (pick == PICK_BY_SHARE_NOT_RAREST || pick == PICK_BY_SHARE) {
        if (isWithoutFunc749288) {
            AddOfKindByShareWithoutFunc749288(kind, pick, isAnyRegion);
        } else {
            AddOfKindByShare(kind, pick, isAnyRegion);
        }
        return;
    }
    if (pick == PICK_RANK_0_TO_2) {
        AddOfKind(kind, PICK_RANK_0, isWithoutFunc749288, isAnyRegion);
        AddOfKind(kind, PICK_RANK_1, isWithoutFunc749288, isAnyRegion);
        AddOfKind(kind, PICK_RANK_2, isWithoutFunc749288, isAnyRegion);
        return;
    }
    if (pick == PICK_RANDOM_RANK_0_TO_2) {
        switch (GetRandom(3)) {
        case 0:
            AddOfKind(kind, PICK_RANK_0, isWithoutFunc749288, isAnyRegion);
            break;
        case 1:
            AddOfKind(kind, PICK_RANK_1, isWithoutFunc749288, isAnyRegion);
            break;
        case 2:
            AddOfKind(kind, PICK_RANK_2, isWithoutFunc749288, isAnyRegion);
            break;
        }
        return;
    }

    const SvTownDataUnkEE28 ranks(GetGardenData()->townData.unk_0xEE28);
    u32 group;
    if (pick == PICK_RANK_0) {
        group = ranks.GetGroupOfRank0(kind);
    } else if (pick == PICK_RANK_1) {
        group = ranks.GetGroupOfRank1(kind);
    } else if (pick == PICK_RANK_2) {
        group = ranks.GetGroupOfRank2(kind);
    } else if (pick == PICK_RANK_3) {
        group = ranks.GetGroupOfRank3(kind);
    } else {
        group = pick;
    }
    const ItemNameRange* range = Func5360A8(kind);
    const u16 first = range->first;
    const u32 count = range->count;
    SvFgName firstName(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(firstName);
    const bool isJapan = IsJapaneseTownOrAny(isAnyRegion);
    if (isWithoutFunc749288) {
        for (u32 i = 0; i < count; i++, entry++) {
            if (GetGroupOfEntry(entry) == group && !Func749288(entry) && IsAllowedIn(entry, isJapan)) {
                AddName(first + i);
            }
        }
    } else {
        for (u32 i = 0; i < count; i++, entry++) {
            if (GetGroupOfEntry(entry) == group && IsAllowedIn(entry, isJapan)) {
                AddName(first + i);
            }
        }
    }
}

// 0x006F376C (name is ours)
bool SvFgNameSet::AddOfKindByShareWithoutFunc749288(u32 kind, u32 pick, bool isAnyRegion)
{
    const ItemNameRange* range = Func5360A8(kind);
    const u16 first = range->first;
    const u32 count = range->count;
    SvFgName firstName(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(firstName);
    const bool isJapan = IsJapaneseTownOrAny(isAnyRegion);
    const SvTownDataUnkEE28 ranks(GetGardenData()->townData.unk_0xEE28);
    const u32 share0 = ranks.GetShareOfGroup0(kind);
    const u32 share1 = ranks.GetShareOfGroup1(kind);
    const u32 share2 = ranks.GetShareOfGroup2(kind);
    const u32 share3 = ranks.GetShareOfGroup3(kind);

    if (pick == PICK_BY_SHARE_NOT_RAREST) {
        const u32 rarest = ranks.GetGroupOfRank3(kind);
        for (u32 i = 0; i < count; i++, entry++) {
            if (GetGroupOfEntry(entry) == rarest) {
                continue;
            }
            if (Func749288(entry)) {
                continue;
            }
            if (!IsAllowedIn(entry, isJapan)) {
                continue;
            }
            AddNameByShare(entry->group, first + i, share0, share1, share2, share3);
        }
    } else {
        for (u32 i = 0; i < count; i++, entry++) {
            if (Func749288(entry)) {
                continue;
            }
            if (!IsAllowedIn(entry, isJapan)) {
                continue;
            }
            AddNameByShare(entry->group, first + i, share0, share1, share2, share3);
        }
    }
    if (Count() != 0) {
        return true;
    }

    // otherwise the most common group, then the first allowed item
    AddOfKind(kind, ranks.GetGroupOfRank0(kind), true, isAnyRegion);
    if (Count() == 0) {
        const item::ParamItemEntry* other = item::GetParamItemEntry(firstName);
        if (other != NULL) {
            for (u32 i = 0; i < count; i++, other++) {
                if (!Func749288(other) && IsAllowedIn(other, isJapan)) {
                    AddName(first + i);
                    break;
                }
            }
        }
    }
    return false;
}

// 0x006F3C60 (name is ours)
bool SvFgNameSet::KeepKind(u32 kind)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryKind = entry->kind;
        if (entryKind >= item::KIND_END) {
            entryKind = 0;
        }
        if (entryKind != kind) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F3D94 (name is ours)
bool SvFgNameSet::KeepByte15(u32 value)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryValue = entry->unk_0x12[3] & 0xF;
        if (entryValue >= 11) {
            entryValue = 0;
        }
        if (entryValue != value) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F3ECC (name is ours)
bool SvFgNameSet::KeepColor(u32 color)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryColor = entry->unk_0x18 >> 4;
        if (entryColor >= 15) {
            entryColor = 0;
        }
        if (entryColor != color) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F4004 (name is ours)
void SvFgNameSet::AddSeries(u32 series)
{
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    const bool isJapan = IsJapaneseTown();
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        if (item::GetSeriesOfEntry(entry) == series && IsAllowedIn(entry, isJapan)) {
            SetBit(i);
        }
    }
}

// 0x006F41E8 (name is ours)
bool SvFgNameSet::KeepSeries(u32 series)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        if (item::GetSeriesOfEntry(entry) != series) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}

// 0x006F40B4 (name is ours)
bool SvFgNameSet::KeepParamKind(u32 paramKind)
{
    const s32 kept = PickRandomIndex();
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        u32 entryParamKind = entry->paramKind;
        if (entryParamKind >= item::PARAM_KIND_NUM) {
            entryParamKind = 0;
        }
        if (entryParamKind != paramKind) {
            ResetBit(i);
        }
    }
    return KeepIfEmpty(kept);
}
