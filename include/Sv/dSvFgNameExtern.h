#pragma once

// Game functions that the SvFgName code of the save data calls (not decompiled yet; names are ours unless stated).

#include "decomp.h"

struct SvFgName;
struct SvFgNameSet;
struct SvPersonalId;
namespace item {
struct ParamItemEntry;
} // namespace item

// a random number in [0, max) (from a random float of the game)
s32 Func2FC2EC(s32 max); // 0x002FC2EC
// the price of an item (item::GetPrice falls into it with a nop; OrderList::vf_0x2C gives it * 1.2; name is ours)
s32 GetItemPrice(const SvFgName* name); // 0x003055C8
// the item of an index in a set of item names
SvFgName Func1AD37C(s32 index, SvFgNameSet* set); // 0x001AD37C
// the item at 0x5E4 of an object of the game (two callers in the code around 0x692B00, which call its slot 0x90 first)
SvFgName Func6BB164(const void* object); // 0x006BB164
// sets a value of the flags of an item from the player data (the value of GetDefaultSaveNo or 0)
bool Func304EA0(SvFgName* item, u32 a, u32 saveNo, u32 b); // 0x00304EA0

// (copies of inline functions of the item headers) a value of the parameters of an item
bool Func749394(const item::ParamItemEntry* entry); // 0x00749394

// (the letter helper Func6BC774) the id is the given player
bool Func311B44(const SvPersonalId* id, const SvPersonalId* player); // 0x00311B44
