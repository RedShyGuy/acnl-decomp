#pragma once

// The sick villager (SvNpcSickness in Sv/dSvNpc.h; all names are ours) and the list of the villagers whose birthday is
// today. The day change of the villagers (0x0030C97C) rebuilds the birthday list, updates the sickness
// (UpdateSicknessDay) and then rolls for a new sick villager (RollSickness).

#include "decomp.h"
#include "Sv/dSvNpc.h"

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

struct BitSet32;

// the sick villager (state sick; with isWellToo also well again), -1: none
s32 GetSickVillager(const SvNpc* npcs, bool isWellToo); // 0x0030977C (Thumb)
// the villager is the sick one (sick or well again)
bool IsSickVillager(SvNpc* npcs, const SvNpc* npc); // 0x00118E3C (Thumb)
// a day of the sickness on the date: well again (sends the thanks and resets) / one day less with medicine (or after
// three days); false: nobody sick or well again
bool UpdateSicknessRecovery(SvNpc* npcs, const nn::fnd::DateTimeParameters* date); // 0x0030A4BC (Thumb)
// the day change of the sickness by the days since the last play: cancelled on some events and on the birthday of the
// sick villager (see the bug at SvNpcSickness), else a day of the sickness for each day
void UpdateSicknessDay(SvNpc* npcs, s32 days); // 0x0010D450 (Thumb)
// a candidate may get sick: not on Toy Day, Halloween and the birthday of a villager, not before the store is T&T Mart and
// not on the renovation day of the store, not while a villager is sick; the chance grows by the days (at most by the days
// since the last reset) and the villager is removed from the candidates
void RollSickness(SvNpc* npcs, BitSet32* candidates, s32 days); // 0x005B7B30

// the list of the villagers whose birthday is today (two places, -1: empty; 0x0010EA0C rebuilds it on each day change):
// cleared / added (the place, -1: full) / the place of a villager (-1: not in the list)
void ClearBirthdayVillagers(); // 0x0051E3C4
s32 AddBirthdayVillager(s32 villager); // 0x0051E374
s32 FindBirthdayVillager(s32 villager); // 0x00309D64
// the birthday of the villager is on the date (NULL: today; no entry: the 1st of January)
bool IsVillagerBirthday(const SvNpc* npc, const nn::fnd::DateTimeParameters* date); // 0x00309AE4 (Thumb)

// (game code, not decompiled yet; names are ours) the record of the player at the villager (NULL: none) / a letter of
// the villager with a present is made / sent to the player (true: sent) / a present of the villager is kept for the player
// (the player is not in the town)
SvNpcHomeHistory* FindNpcHomeHistory(SvNpc* npc, const SvPlayerId* player); // 0x001198B0 (Thumb)
void Func30D044(SvMail* mail, u16 villagerId, const SvPersonalId* player, u32 kind, SvFgName present,
                s32 value); // 0x0030D044
bool Func30D88C(SvNpc* npc, SvMail* mail, const SvPersonalId* player, u32 a, u32 b, u8* result); // 0x0030D88C (Thumb)
struct SvPlayerUnk8EBE;
void Func30D960(SvPlayerUnk8EBE* data, u32 kind, u16 villagerId, u32 present, u32 value); // 0x0030D960
