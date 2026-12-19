// The Thumb helpers of the item lists of a villager (Sv/dSvNpcGifts.h; all names are ours).

#include "Sv/dSvNpcGifts.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "script/dScriptExtern.h"

namespace {
// the number of places of the two item lists
const s32 NPC_ITEM_LIST_NUM = 4;
} // namespace

// ---------------------------------------------------------------------------------------------------------------------
// BitSet32

// 0x00116E48 (name is ours)
void BitSet32::Add(u32 index)
{
    if (index < num) {
        const u32 bit = 1 << index;
        if ((bits & bit) == 0) {
            bits |= bit;
            count++;
        }
    }
}

// 0x00116E66 (name is ours)
void BitSet32::Remove(u32 index)
{
    if (index < num) {
        const u32 bit = 1 << index;
        if ((bits & bit) != 0) {
            bits &= ~bit;
            count--;
        }
    }
}

// 0x00116EBC (name is ours)
void BitSet32::Init(u32 num, bool isFull)
{
    this->num = num;
    if (isFull) {
        bits = (1 << num) - 1;
        count = num;
    } else {
        bits = 0;
        count = 0;
    }
}

// 0x00116ED6 (name is ours)
BitSet32::BitSet32(u32 num, u32 bits) : num(num), bits(bits), count(0)
{
    for (s32 i = 0; i < static_cast<s32>(num); i++) {
        if ((1 << i) & bits) {
            count++;
        }
    }
}

// 0x0011B50E (name is ours)
bool BitSet32::Test(u32 index) const
{
    if (index < num && (bits & (1 << index)) != 0) {
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------------------------------------------------
// the item lists of the villagers

// 0x00111F84 (name is ours)
bool IsFurnitureOfType(const SvFgName* item, u32 type)
{
    if (Func30B658(item)) {
        const u32 itemType = GetFurnitureType(item);
        if (itemType != 13 && itemType == type) {
            return true;
        }
    }
    return false;
}

// 0x0011262C (name is ours)
void Func11262C(SvNpc* npc, const SvFgName* item)
{
    if (item->IsEmpty()) {
        return;
    }
    Func311AE8(npc);
    SvFgName* items = npc->unk_0x8D6;
    for (s32 i = 0; i < NPC_ITEM_LIST_NUM; i++) {
        if (items[i].IsName(SvFgName::NAME_EMPTY)) {
            items[i] = *item;
            return;
        }
    }
    // full: the oldest item goes
    items[0] = SvFgName::s_Empty;
    Func311AE8(npc);
    items[NPC_ITEM_LIST_NUM - 1] = *item;
}

// 0x001126A0 (name is ours)
bool Func1126A0(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return false;
    }
    if (!Func30B658(item)) {
        return false;
    }
    switch (item->GetKind()) {
    case item::KIND_DUMMY_FTR:
    case item::KIND_TOPS:
    case item::KIND_CAP:
    case item::KIND_ACCE:
    case item::KIND_UMBRELLA:
    case item::KIND_INSECT:
    case item::KIND_FISH:
    case item::KIND_FOSSIL:
    case item::KIND_HANIWA:
    case item::KIND_FRUIT:
    case item::KIND_SHELL:
    case item::KIND_FLOWER:
    case item::KIND_PICTURE:
    case item::KIND_FAKE_PICTURE:
    case item::KIND_SCULPTURE:
    case item::KIND_FAKE_SCULPTURE:
        return true;
    default:
        return false;
    }
}

// 0x00112710 (name is ours)
SvNpcHomeHistory* GetNpcHomeHistory(SvNpc* npc, u32 index)
{
    if (index < 16) {
        return &npc->home[index];
    }
    return NULL;
}

// 0x00113CBC (name is ours)
bool Func113CBC(SvNpc* npc, const SvFgName* item)
{
    if (item->IsEmpty()) {
        return false;
    }
    const u16 id = GetFgNameId(item);
    SvFgName* items = npc->unk_0x8C6;
    for (s32 i = 0; i < NPC_ITEM_LIST_NUM; i++) {
        if (items[i].IsName(id)) {
            items[i] = SvFgName::s_Empty;
            Func3132E4(npc);
            return true;
        }
    }
    return false;
}

// 0x00113D14 (name is ours)
// 0x0011B394 (copy)
SvFgName* Func113D14(SvNpc* npc, s32 index)
{
    if (static_cast<u32>(index) < NPC_ITEM_LIST_NUM) {
        return &npc->unk_0x8C6[index];
    }
    return NULL;
}

// 0x00118BDC (name is ours)
bool HasRoomForVillager(SvNpc* npcs)
{
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    if (data->unk_0x196F4 != 0xFFFF) {
        return false;
    }
    s32 count = 0;
    for (u32 i = 0; i < 10; i++) {
        if (Func302050(&npcs[i].npc)) {
            count++;
        }
    }
    if (Func302050(&data->unk_0x1767A.unk_0x0) && data->unk_0x172F4_4) {
        count++;
    }
    SvNpc* kept = &GetGardenPlus()->data.npcData.unk_0x1976C[2];
    if (Func302050(&kept->npc) && Func3111FC(kept)) {
        count++;
    }
    if (Func302050(&data->unk_0x185F6.unk_0x0)) {
        count++;
    }
    return count < 10;
}

// 0x0011B424 (name is ours)
SvNpc* GetKeptVillager(SvNpc* list, s32 row, s32 index)
{
    return &list[row * 2 + index];
}

// 0x00118CB4 (name is ours)
s32 Func118CB4(SvNpc* npcs, const SvNpcRef* npc)
{
    return FindVillagerIndex(npc, npcs, 10);
}

namespace {
// the empty items of a list of four move to the end (the order of the others stays)
DECOMP_ALWAYS_INLINE void PackItemList(SvFgName* items)
{
    for (s32 i = 0; i < NPC_ITEM_LIST_NUM - 1; i++) {
        SvFgName* item = &items[i];
        if (item->IsEmpty()) {
            s32 j = i + 1;
            for (; j < NPC_ITEM_LIST_NUM; j++) {
                if (!items[j].IsEmpty()) {
                    break;
                }
            }
            if (j >= NPC_ITEM_LIST_NUM) {
                return;
            }
            *item = items[j];
            items[j] = SvFgName::s_Empty;
        }
    }
}
} // namespace

// 0x00311AE8 (name is ours)
void Func311AE8(SvNpc* npc)
{
    PackItemList(npc->unk_0x8D6);
}

// 0x003132E4 (name is ours)
void Func3132E4(SvNpc* npc)
{
    PackItemList(npc->unk_0x8C6);
}
