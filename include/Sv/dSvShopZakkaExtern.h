#pragma once

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Item/item_Api.h"
#include "Sv/dSvFgCategory.h"
#include "nn/fnd/fnd_DateTime.h"

// Game functions that the shop of the Nooklings (dSvShopZakka.cpp) calls, not decompiled yet (names after the
// addresses while the purpose is unknown).
struct SvFgName;
struct SvLeifShop;
struct SvShopZakka;
namespace hha {
struct FengShuiCounts;
} // namespace hha
struct SvTownHistory;


// (the restocking, Restock) the item sets: the group item::GROUP_WALL_FURNITURE (SetupFgNameSet with 51; the group
// is ParamItemEntry::group) / the items of a category with a group (special groups 1..8) / a value
// / the items are picked at random into the places / the number of items of the set
struct SvFgNameSet;
void Func304A5C(SvFgNameSet* set, u32 a); // 0x00304A5C
void Func30031C(SvFgName* items, u32 num, SvFgNameSet* set); // 0x0030031C
// (name is ours) the event id is on one of the days from date + from to date + to (both included);
// isGameDate as for event::IsEventOnDate; never in the dream town (the restocking uses (5, today, 0, 30, 1))
bool IsEventInDays(u32 id, nn::fnd::DateTimeParameters date, s32 from, s32 to, s32 isGameDate); // 0x0030141C
bool Func303C2C(const SvFgName* item); // 0x00303C2C
// (name is ours) the average feng shui counts of the players (hha::g_FengShuiAverage)
const hha::FengShuiCounts* GetFengShuiAverage(); // 0x00303C0C
// the remainder (low word) and the quotient (high word) of a division by 20
u64 Func77A6D4(s32 value); // 0x0077A6D4
