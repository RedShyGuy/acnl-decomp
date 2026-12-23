#include "Sv/dSvTown.h"

#include <string.h>

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Item/item_Api.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvShopZakkaExtern.h"

// The lost and found of the town (SvTownData::lostAndFound; all names are ours).

namespace {
const u32 SLOT_NUM = 16;
// AddRandomFurniture fills up to this many slots, AddRandomItems up to this many
const s32 FURNITURE_FILL_NUM = 3;
const s32 RANDOM_FILL_NUM = 5;
} // namespace

// 0x001B2118 (name is ours)
void SvLostAndFound::Compact()
{
    for (u32 i = 0; i < SLOT_NUM; i++) {
        if (!lostAndFoundItems[i].IsEmpty()) {
            continue;
        }
        u32 j = i + 1;
        for (; j < SLOT_NUM; j++) {
            if (!lostAndFoundItems[j].IsEmpty()) {
                break;
            }
        }
        if (j >= SLOT_NUM) {
            return;
        }
        lostAndFoundItems[i] = lostAndFoundItems[j];
        values[i] = values[j];
        lostAndFoundItems[j] = SvFgName::s_Empty;
        values[j] = 0;
    }
}

// 0x001B21B4 (name is ours)
void SvLostAndFound::RemoveAt(s32 index, s32 x, s32 z, bool)
{
    if (index < 0 || index >= static_cast<s32>(SLOT_NUM)) {
        return;
    }
    lostAndFoundItems[index] = SvFgName::s_Empty;
    values[index] = 0;
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        field->PlaceItem(SvFgName::s_Empty, x, z, 0);
        fgobj::RefreshUnit(x, z, true);
    }
}

// 0x001B222C (name is ours)
void SvLostAndFound::AddRandomFurniture()
{
    s32 count = 0;
    for (u32 i = 0; i < SLOT_NUM; i++) {
        if (!lostAndFoundItems[i].IsEmpty()) {
            count++;
        }
    }
    SvFgNameSet set;
    set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_0, false);
    SvFgName items[FURNITURE_FILL_NUM];
    Func30031C(items, FURNITURE_FILL_NUM, &set);
    for (u32 n = 0; count < FURNITURE_FILL_NUM; count++, n++) {
        const SvFgName& item = items[n];
        if (item.GetKind() == item::KIND_YUTARO_LAMP) {
            continue;
        }
        Compact();
        for (u32 i = 0; i < SLOT_NUM; i++) {
            if (lostAndFoundItems[i].IsEmpty()) {
                SetAt(i, item, 0);
                break;
            }
        }
    }
}

// 0x001B2354 (name is ours)
void SvLostAndFound::AddRandomItems(s32 count)
{
    if (count == 0) {
        return;
    }
    if (!IsStructurePlaced(STRUCTURE_POLICE_STATION_MODERN) && !IsStructurePlaced(STRUCTURE_POLICE_STATION_CLASSIC)) {
        return;
    }
    Compact();
    std::memset(values, 0, sizeof(values));
    for (s32 n = 0; n < count; n++) {
        s32 used = 0;
        for (u32 i = 0; i < SLOT_NUM; i++) {
            const SvFgName& slot = values[i] != 0 ? SvFgName::s_Empty : lostAndFoundItems[i];
            if (!slot.IsEmpty()) {
                used++;
            }
        }
        if (used >= RANDOM_FILL_NUM) {
            return;
        }
        const f32 random = GetRandomF(100.0f);
        SvFgName item;
        if (random < 10.0f) {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_0, false);
            Func30031C(&item, 1, &set);
        } else if (random < 20.0f) {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
            Func30031C(&item, 1, &set);
        } else if (random < 30.0f) {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_SEED, item::GROUP_FLOWER_BAGS, false);
            Func30031C(&item, 1, &set);
        } else if (random < 37.0f) {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PITFALL_SEED));
        } else if (random < 42.0f) {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_PAPER, item::GROUP_STATIONERY, false);
            Func30031C(&item, 1, &set);
        } else if (random < 47.0f) {
            SvFgNameSet set;
            set.AddOfKind(item::KIND_UMBRELLA, item::GROUP_UNKNOWN_45, false);
            Func30031C(&item, 1, &set);
        } else if (random < 50.0f) {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TRICKY_PITFALL_SEED));
        } else {
            continue;
        }
        if (item.IsEmpty() || item.GetKind() == item::KIND_YUTARO_LAMP) {
            continue;
        }
        Compact();
        for (u32 i = 0; i < SLOT_NUM; i++) {
            if (lostAndFoundItems[i].IsEmpty()) {
                SetAt(i, item, 0);
                break;
            }
        }
    }
}

// 0x001B26D0 (name is ours)
bool SvLostAndFound::Add(const SvFgName* item, u32 value)
{
    if (item->GetKind() == item::KIND_YUTARO_LAMP) {
        return true;
    }
    Compact();
    for (u32 i = 0; i < SLOT_NUM; i++) {
        if (lostAndFoundItems[i].IsEmpty()) {
            return SetAt(i, *item, value);
        }
    }
    return false;
}

// 0x001B2740 (name is ours)
void SvLostAndFound::Clear()
{
    for (u32 i = 0; i < SLOT_NUM; i++) {
        lostAndFoundItems[i] = SvFgName::s_Empty;
        values[i] = 0;
    }
}

// 0x001B2778 (name is ours)
void SvLostAndFound::ClearCommonAll()
{
    for (u32 i = 0; i < SLOT_NUM; i++) {
        lostAndFoundItems[i].ClearCommon();
    }
}

// 0x001B279C (name is ours)
bool SvLostAndFound::SetAtKeepValue(u32 index, const SvFgName& item)
{
    return SetAt(index, item, values[index] != 0);
}

// 0x001B27B0 (name is ours)
bool SvLostAndFound::SetAt(u32 index, const SvFgName& item, u8 value)
{
    SvFgName stored(item);
    if (item::IsMoney(stored)) {
        stored.ClearUnkFlag0();
    }
    if (item.GetKind() == item::KIND_LOST_QUEST) {
        GetGardenData()->GetNpcData()->villagers.unk_0x1764A.Func30C5E4();
        return false;
    }
    if (index >= SLOT_NUM) {
        return false;
    }
    if (item.Func769190()) {
        lostAndFoundItems[index] = stored;
        lostAndFoundItems[index].ClearCommon();
        values[index] = value;
        return true;
    }
    if (!Func769CE4(&item)) {
        return false;
    }
    SvFgName copy(stored);
    const u32 kind = copy.GetKind();
    if (kind == item::KIND_BEFORE_FOSSIL) {
        if (copy.IsBuried()) {
            return false;
        }
        copy.ClearCommon();
    } else {
        copy.ClearCommon();
        if (kind == item::KIND_FISH || kind == item::KIND_INSECT) {
            return false;
        }
        if (kind == item::KIND_MUSH_FTR) {
            copy = copy.Func6BA7E8();
        }
    }
    lostAndFoundItems[index] = copy;
    values[index] = value;
    return true;
}

// 0x001B2968
SvLostAndFound::SvLostAndFound()
{
    for (u32 i = 0; i < SLOT_NUM; i++) {
        lostAndFoundItems[i] = SvFgName::s_Empty;
    }
}

// 0x0070C294
const SvFgName* SvLostAndFound::GetDisplayItem(u32 index) const
{
    if (values[index]) {
        return &SvFgName::s_Empty;
    }
    return &lostAndFoundItems[index];
}
