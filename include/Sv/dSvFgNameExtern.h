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
// the item of an index in a set of item names
SvFgName Func1AD37C(s32 index, SvFgNameSet* set); // 0x001AD37C
// the item at 0x5E4 of an object of the game (two callers in the code around 0x692B00, which call its slot 0x90 first)
SvFgName Func6BB164(const void* object); // 0x006BB164

// (Func749394, the furniture kind of an item is not the default one, is declared in Bs/dBsFtrMgrExtern.h)

