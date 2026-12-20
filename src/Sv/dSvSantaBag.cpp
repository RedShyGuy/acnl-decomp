#include "Sv/dSvPlayer.h"

#include "Bs/dBsMenuMgr.h"
#include "event/event_Extern.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"

// The Santa bag of the player (SvPlayer::santaBagInv: ten presents for the villagers; all names are ours).

namespace {
const u32 SANTA_BAG_NUM = 10;
const u32 VILLAGER_NUM = 10;
// FillSantaBag swaps this many random pairs
const u32 SHUFFLE_NUM = 20;

// (inline, a copy SvGetSantaBagItem 0x0070CB28) the item of a slot when it is a usual item or Func769190, else the empty item
DECOMP_ALWAYS_INLINE const SvFgName* GetSantaBagItem(const SvFgName* bag, u32 index)
{
    if (index < SANTA_BAG_NUM && (bag[index].Func769190() || bag[index].IsUsual())) {
        return &bag[index];
    }
    return &SvFgName::s_Empty;
}
} // namespace

// 0x001B513C (name is ours)
void SvRemoveSantaBagItem(SvFgName* bag)
{
    bag[BsMenuMgr::s_SantaBagIndex] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
    BsMenuMgr::s_SantaBagIndex = -1;
}

// 0x001B5184 (name is ours)
void SvClearSantaBag(SvFgName* bag)
{
    for (u32 i = 0; i < SANTA_BAG_NUM; i++) {
        bag[i] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
    }
    BsMenuMgr::s_SantaBagIndex = -1;
}

// 0x001B51E0 (name is ours)
void SvFillSantaBag(SvFgName* bag)
{
    for (u32 i = 0; i < SANTA_BAG_NUM; i++) {
        bag[i] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
    }
    BsMenuMgr::s_SantaBagIndex = -1;
    u32 count = 0;
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, i));
        if (npc == NULL) {
            continue;
        }
        const SvFgName* wish = &npc->unk_0x8EA;
        for (u32 j = 0; j < SANTA_BAG_NUM; j++) {
            if (GetSantaBagItem(bag, j)->IsEmpty()) {
                bag[j] = *wish;
                break;
            }
        }
        count++;
    }
    for (u32 i = 0; i < SHUFFLE_NUM; i++) {
        SvFgName* a = &bag[GetRandom(count)];
        SvFgName* b = &bag[GetRandom(count)];
        SvFgName temp(*a);
        *a = *b;
        *b = temp;
    }
}

// 0x0070CA88 (name is ours)
bool SvIsSantaBagSlotEmpty(const SvFgName* bag, u32 index)
{
    return GetSantaBagItem(bag, index)->IsEmpty();
}

// 0x0070CAD0 (name is ours)
const SvFgName* SvGetSelectedSantaBagItem(const SvFgName* bag)
{
    return GetSantaBagItem(bag, BsMenuMgr::s_SantaBagIndex);
}

// 0x0070CB28 (name is ours)
const SvFgName* SvGetSantaBagItem(const SvFgName* bag, u32 index)
{
    return GetSantaBagItem(bag, index);
}
