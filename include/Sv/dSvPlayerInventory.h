#pragma once

// The pockets of a player: 16 items and how each one looks.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvFgName.h"
#include "Item/item_Api.h"

struct SvPlayerInventory {
    // how an item in the inventory looks (names after libgarden)
    enum ItemAppearance : u8 {
        ITEM_APPEARANCE_DEFAULT = 0,
        ITEM_APPEARANCE_PRESENT = 1,
        ITEM_APPEARANCE_MAIL = 2,
        ITEM_APPEARANCE_WRAP_PRESENT = 3,
    };

    static const u32 SIZE = 0x10;

    // the item in the slot (the empty item for a wrong index or an item that cannot be there)
    const SvFgName* GetItem(unsigned int index, ItemAppearance* pAppearance = NULL) const; // 0x007250DC | libgarden [tier A]
    // puts the item into the first empty slot
    bool AddItem(const SvFgName& item, ItemAppearance appearance, SvFgName* pNewItem); // 0x003233A4 | libgarden [tier A]
    bool SetItem(unsigned int index, const SvFgName& item, ItemAppearance appearance, SvFgName* pNewItem); // 0x00323484 | libgarden [tier A]
    // the appearance of the slot (ITEM_APPEARANCE_DEFAULT for a wrong index; name is ours)
    ItemAppearance GetAppearance(u32 index) const; // 0x00725230
    // empties all slots
    void Clear(); // 0x00323444 (name is ours)
    // the first slot that is empty (-1: none; name is ours)
    s32 FindEmptySlot() const; // 0x00724E68
    // a slot holds an item of the kind with the appearance (name is ours)
    bool ContainsKind(item::Kind kind, ItemAppearance appearance) const; // 0x00724DF4
    // a test of the pockets for item that depends on the tour (TourData; meaning unknown)
    bool Func72503C(SvFgName item) const; // 0x0072503C
    // (game code, not decompiled yet; names are ours) the items and appearances of two slots change places / the
    // appearance of a slot is set
    void Swap(u32 a, u32 b); // 0x00323820
    bool SetAppearance(u32 index, ItemAppearance appearance); // 0x00323894 (false: index out of range)

    u32 Func72519C() const; // 0x0072519C
    // the pockets hold a usual amulet (item::KIND_AMULET) that is not wrapped (ITEM_APPEARANCE_DEFAULT)
    bool HasAmuletInPockets() const; // 0x0023E72C

    /* 0x0000 */ SvFgName items[0x10]; // SIZE
    /* 0x0040 */ u8 appearances[0x10]; // ItemAppearance (research name: item locks; the code reads and writes the appearance)
};
ASSERT_SIZE(SvPlayerInventory, 0x50);

// the bells the player has with the pockets (inventory: SvPlayer::inventory): the pocket money (SvPlayer::pocketMoney)
// and the values of the money bags (item::KIND_MONEY) in the slots that are not wrapped (name is ours; the original reads
// the money relative to the inventory, so the inventory was part of a larger struct there)
u32 GetBellsInPockets(const SvPlayerInventory* inventory); // 0x0071E70C
// the bells the pockets can still take (name is ours): the rest of the pocket money up to 99999, for each slot that is
// not wrapped and holds a money bag the rest up to a bag of 99,000 bells, for each empty slot a bag, and extraBags bags
// more (the ATM passes 0, the villagers who want to buy an item 1)
u32 GetBellsPocketsCanTake(const SvPlayerInventory* inventory, u32 extraBags); // 0x0071E7F0

