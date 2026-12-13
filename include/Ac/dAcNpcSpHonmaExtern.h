#pragma once

#include "decomp.h"

class SvFgName;
struct SvHhaEvaluation;
namespace item {
struct ParamItemEntry;
} // namespace item

// The functions of the game that Lyle (AcNpcSpHonma) calls (not decompiled yet; names after the addresses).

// the items of Tom Nook's home (SvTownShops::nooksHomeItems): Lyle stands at his desk (AcNpcSpHonma::EndInitialize;
// the code calls it through the veneer 0x00304E6C)
bool Func71F360(const SvFgName* items); // 0x0071F360
// a value of the item by the byte +0xD of its entry (the table 0x00878EBC; the points of the item in the message
// NPC_HONMA_COMMENTARY_ITEM_POINTS)
u32 Func74926C(const item::ParamItemEntry* entry); // 0x0074926C
// the series of the item in STR_Item_series (101 without an entry)
u32 Func769B68(const SvFgName* item); // 0x00769B68
// the kind of the bonus of a happy item (EventCommentary with EVENT_COMMENTARY_THEME_BONUS)
u32 Func6FC1BC(const SvFgName* item); // 0x006FC1BC
// the bits 2, 0 and 1 of SvHhaEvaluation::houseUnk15 (inline copies in the shared code)
bool Func70F9E0(const SvHhaEvaluation* evaluation); // 0x0070F9E0
bool Func70F9F0(const SvHhaEvaluation* evaluation); // 0x0070F9F0
bool Func70F9FC(const SvHhaEvaluation* evaluation); // 0x0070F9FC
