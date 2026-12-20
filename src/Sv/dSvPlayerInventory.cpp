#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Item/item_Api.h"
#include "Other/dAddressBook.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvPlayer.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvStrc.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "Ac/dAcFtr.h"

namespace {
// the pocket money holds at most this
const u32 POCKET_MONEY_MAX = 99999;
} // namespace

// 0x00724DF4 (name is ours)
bool SvPlayerInventory::ContainsKind(item::Kind kind, ItemAppearance appearance) const
{
    for (u32 i = 0; i < SIZE; i++) {
        if (items[i].GetKind() == kind && GetAppearance(i) == appearance) {
            return true;
        }
    }
    return false;
}

// 0x00725230 (name is ours)
SvPlayerInventory::ItemAppearance SvPlayerInventory::GetAppearance(u32 index) const
{
    if (index < SIZE) {
        return static_cast<ItemAppearance>(appearances[index]);
    }
    return ITEM_APPEARANCE_DEFAULT;
}

// 0x007250DC | libgarden [tier A]
DECOMP_NOINLINE const SvFgName* SvPlayerInventory::GetItem(unsigned int index, ItemAppearance* pAppearance) const
{
    ItemAppearance appearance = ITEM_APPEARANCE_DEFAULT;
    if (pAppearance == NULL) {
        pAppearance = &appearance;
    }
    if (index < SIZE) {
        const SvFgName* item = &items[index];
        *pAppearance = static_cast<ItemAppearance>(appearances[index]);
        if (item->IsEmpty() || item->CanBeInInventory()) {
            return item;
        }
    }
    return &SvFgName::s_Empty;
}

// 0x0071E70C (name is ours)
DECOMP_NOINLINE u32 GetBellsInPockets(const SvPlayerInventory* inventory)
{
    const SvPlayer* player = reinterpret_cast<const SvPlayer*>(reinterpret_cast<const u8*>(inventory) -
                                                               offsetof(SvPlayer, inventory));
    u32 bells = player->pocketMoney.Get();
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        if (inventory->GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT &&
            inventory->GetItem(i)->GetKind() == item::KIND_MONEY) {
            bells += inventory->GetItem(i)->GetItemPrice();
        }
    }
    return bells;
}

// 0x0071E7F0 (name is ours)
u32 GetBellsPocketsCanTake(const SvPlayerInventory* inventory, u32 extraBags)
{
    const SvPlayer* player = reinterpret_cast<const SvPlayer*>(reinterpret_cast<const u8*>(inventory) -
                                                               offsetof(SvPlayer, inventory));
    u32 bells = POCKET_MONEY_MAX - player->pocketMoney.Get();
    const s32 bagPrice = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_99_000_BELLS)).GetItemPrice();
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        if (inventory->GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT &&
            inventory->GetItem(i)->GetKind() == item::KIND_MONEY) {
            bells += bagPrice - inventory->GetItem(i)->GetItemPrice();
        } else if (inventory->GetItem(i)->IsEmpty()) {
            bells += bagPrice;
        }
    }
    return extraBags * bagPrice + bells;
}

// 0x003233A4 | libgarden [tier A]
bool SvPlayerInventory::AddItem(const SvFgName& item, ItemAppearance appearance, SvFgName* pNewItem)
{
    s32 slot = -1;
    for (s32 i = 0; i < static_cast<s32>(SIZE); i++) {
        if (GetItem(i)->IsEmpty()) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return false;
    }
    return SetItem(slot, item, appearance, pNewItem);
}

// 0x00323444 (name is ours)
void SvPlayerInventory::Clear()
{
    u8* appearance = appearances;
    for (SvFgName* item = items; item < items + SIZE; item++) {
        *item = SvFgName::s_Empty;
        *appearance++ = ITEM_APPEARANCE_DEFAULT;
    }
}

// 0x00323484 | libgarden [tier A]
DECOMP_NOINLINE bool SvPlayerInventory::SetItem(unsigned int index, const SvFgName& item, ItemAppearance appearance, SvFgName* pNewItem)
{
    if (index >= SIZE) {
        return false;
    }
    SvFgName newItem(item);
    if (item::IsMoney(newItem)) {
        // money picked up into the pockets of the current player counts as earned bells
        SvPlayer* player = g_PlayerWork.own.pPlayer;
        if (player != NULL && &player->inventory == this && newItem.GetUnkFlag0()) {
            s32 price = item::GetPrice(newItem);
            GetCensus()->AddBellsEarned(price);
        }
        newItem.ClearUnkFlag0();
    }
    if (!newItem.PrepareForInventory()) {
        return false;
    }
    const item::KindParamEntry* entry = item::GetKindParamEntry(newItem);
    bool isMail = entry != NULL && (entry->flags2 >> 7) != 0;
    items[index] = newItem;
    appearances[index] = isMail ? ITEM_APPEARANCE_MAIL : appearance;
    if (pNewItem != NULL) {
        *pNewItem = newItem;
    }
    return true;
}

// 0x0023E72C (name is ours)
bool SvPlayerInventory::HasAmuletInPockets() const
{
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        SvPlayerInventory::ItemAppearance appearance;
        const SvFgName* item = GetItem(i, &appearance);
        if (appearance == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT && item->IsUsual() &&
            item->GetKind() == item::KIND_AMULET) {
            return true;
        }
    }
    return false;
}

// 0x002BFF98 (the item into the slot of the pockets, as an unwrapped / wrapped item by appearance; isUnlocked: the new and
// the old item become unlocked; the own player with a usual amulet in the pockets gets progress on the initiative
// LuckyItem, not in a dream town)
bool Func2BFF98(SvPlayerInventory* inventory, u32 slot, const SvFgName* item, u32 a, u32 b)
{
    SvFgName oldItem;
    if (!inventory->SetItem(slot, *item, static_cast<SvPlayerInventory::ItemAppearance>(a), &oldItem)) {
        return false;
    }
    if (b != 0) {
        // (the unlocked items follow the pockets in SvPlayer)
        SvPlayerUnlockedItems* unlockedItems = reinterpret_cast<SvPlayerUnlockedItems*>(inventory + 1);
        unlockedItems->Unlock(oldItem, false);
        unlockedItems->Unlock(*item, false);
    }
    SvPlayer* own = g_PlayerWork.own.pPlayer;
    if (own != NULL && &own->inventory == inventory) {
        Func5C7230();
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM && inventory->HasAmuletInPockets()) {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                player->initiative.AddProgress(SvInitiative::LuckyItem, 1);
            }
        }
    }
    return true;
}

// 0x00323894
bool SvPlayerInventory::SetAppearance(u32 index, ItemAppearance appearance)
{
    if (index < SIZE) {
        appearances[index] = appearance;
        return true;
    }
    return false;
}

// (the number of the free slots of the inventory: empty, or with an item that cannot be in the inventory)
// 0x0072519C
u32 SvPlayerInventory::Func72519C() const
{
    u32 count = 0;
    for (u32 i = 0; i < 16; i++) {
        const SvFgName* item = &items[i];
        if (!item->IsEmpty() && !item->CanBeInInventory()) {
            item = &SvFgName::s_Empty;
        }
        if (item->IsEmpty()) {
            count++;
        }
    }
    return count;
}
