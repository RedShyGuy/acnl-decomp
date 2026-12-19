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

// the days between a time and a date (the last two arguments are always 1)
s32 Func303850(const SvTime* time, const nn::fnd::DateTimeParameters* date, s32 a, s32 b); // 0x00303850
bool Func75A6C8(const SvTime* time, s32 a); // 0x0075A6C8
// an entry of the town for a day (the ids 9..12 are the renewals of the Nooklings to the levels 1..4)
// the unlock status of the shop of Leif (0 locked, 1 being built, 2 built, 3 / 4 the levels; the shop of the Nooklings
// sets 0, 3 and 4)
void Func30607C(SvLeifShop* shop, u32 level); // 0x0030607C (Thumb)
// the item hangs on a wall (it becomes the sold-out sign for walls) / a check before the item is replaced on the field
bool Func303BD4(const SvFgName* item); // 0x00303BD4
bool Func30B658(const SvFgName* item); // 0x0030B658

// (the restocking, Restock) the item sets: the group item::GROUP_WALL_FURNITURE (SetupFgNameSet with 51; the group
// is ParamItemEntry::group) / the items of a category with a group (special groups 1..8) / a value
// / the items are picked at random into the places / the number of items of the set
struct SvFgNameSet;
void Func2FC32C(SvFgNameSet* set); // 0x002FC32C
void Func304A5C(SvFgNameSet* set, u32 a); // 0x00304A5C
void Func30031C(SvFgName* items, u32 num, SvFgNameSet* set); // 0x0030031C
u32 Func302FC0(const SvFgNameSet* set); // 0x00302FC0
// (name is ours) the event id is on one of the days from date + from to date + to (both included);
// isGameDate as for event::IsEventOnDate; never in the dream town (the restocking uses (5, today, 0, 30, 1))
bool IsEventInDays(u32 id, nn::fnd::DateTimeParameters date, s32 from, s32 to, s32 isGameDate); // 0x0030141C
// (name is ours) the shape of a furniture item (the low four bits of ParamItemEntry::shape, 0..4; 5 without
// parameters); the last places are sorted by it and a flag
u32 GetFtrShape(const SvFgName* item); // 0x00302EDC
bool Func303C2C(const SvFgName* item); // 0x00303C2C
// (name is ours) the average feng shui counts of the players (hha::g_FengShuiAverage)
const hha::FengShuiCounts* GetFengShuiAverage(); // 0x00303C0C
// the remainder (low word) and the quotient (high word) of a division by 20
u64 Func77A6D4(s32 value); // 0x0077A6D4
