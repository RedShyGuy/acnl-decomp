#pragma once

#include "decomp.h"
#include "Item/item_Api.h"
#include "Sv/dSvFgName.h"

struct SvPlayerUnlockedItems;

// A list of the items of one item kind that are unlocked: their indices within the kind (SvFgName::GetNameOfKind), in
// order, the rest -1 (built by SelectBase::CollectIds for the lists of the catalog; BsMenuCatalog has one). All names
// are ours.
struct SvItemKindList
{
    // the most items of a kind (a kind with more gives an empty list)
    static const u32 INDEX_NUM = 0x6ED;

    // empty: all indices -1, the kind item::KIND_END
    void Clear(); // 0x006F05B8
    // the unlocked items of the kind (false when the kind has more than INDEX_NUM items)
    bool Build(const SvPlayerUnlockedItems* items, u8 kind); // 0x006F02F4
    // the same, only the items of the group (ParamItemEntry::group)
    bool BuildGroup(const SvPlayerUnlockedItems* items, u8 kind, u32 group); // 0x006F0438
    // the items of the group are removed (the others move up)
    void RemoveGroup(u32 group); // 0x006F0608
    // (copies in the shared code) the number of items (up to the first -1) / the name of the item at the index
    // (SvFgName::NAME_EMPTY when the kind does not fit or the index is beyond the number of items of the kind; the
    // index equal to that number is still accepted)
    s32 GetCount() const; // 0x007712C0
    SvFgName::ID GetName(u8 kind, s32 index) const; // 0x00771278

    /* 0x0000 */ u8 kind; // item::Kind
    /* 0x0004 */ s32 indices[INDEX_NUM];
};
ASSERT_SIZE(SvItemKindList, 0x1BB8);

// The type of the global list (names are ours): only it is emptied by a constructor (the static initializer
// 0x00790ADC); the lists of the menus (BsMenuCatalog, SelectBase::CollectIds) are not built at all.
struct SvItemKindListGlobal : public SvItemKindList
{
    // (inline) the same as Clear
    SvItemKindListGlobal()
    {
        for (u32 i = 0; i < INDEX_NUM; i++) {
            indices[i] = -1;
        }
        kind = item::KIND_END;
    }
};

// the list SvPlayerUnlockedItems::IsKindComplete builds
extern SvItemKindListGlobal g_UnlockedKindList;
