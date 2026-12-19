#pragma once

// The item lists of a villager around the items it puts into its house (Thumb helpers of Func5B81BC/Func5B8CE4 in
// Sv/dSvNpcRequests.h; all names are ours). SvNpc::unk_0x8C6[4] is a list of four items (empty ones last) the
// villager has got and may put into its room, SvNpc::unk_0x8D6[4] a list of four items the villager has taken out
// of its room (the oldest one goes when a fifth comes). Functions that callers already declare are declared in their
// headers (Ac/dAcNpcNml_TalkRcptExtern.h: Func118CB4, Func11262C, Func113D14; Sv/dSvInsectConventionExtern.h: BitSet32).

#include "decomp.h"
#include "Sv/dSvNpc.h"

// the item is furniture (Func30B658) of the furniture type type (GetFurnitureType; never for the type 13)
bool IsFurnitureOfType(const SvFgName* item, u32 type); // 0x00111F84 (Thumb)
// the item is furniture (Func30B658) of one of the kinds KIND_DUMMY_FTR, KIND_TOPS, KIND_CAP, KIND_ACCE, KIND_UMBRELLA,
// KIND_INSECT, KIND_FISH, KIND_FOSSIL, KIND_HANIWA, KIND_FRUIT, KIND_SHELL, KIND_FLOWER, KIND_PICTURE, KIND_FAKE_PICTURE,
// KIND_SCULPTURE, KIND_FAKE_SCULPTURE (meaning of the group unknown)
bool Func1126A0(const SvFgName* item); // 0x001126A0 (Thumb)
// the home history of the index (below 16, else NULL)
SvNpcHomeHistory* GetNpcHomeHistory(SvNpc* npc, u32 index); // 0x00112710 (Thumb)
// the item (compared by its id) is removed from the list unk_0x8C6 and the list is packed (false: not in the list)
bool Func113CBC(SvNpc* npc, const SvFgName* item); // 0x00113CBC (Thumb)
// the list unk_0x8D6 / unk_0x8C6 is packed: the empty items move to the end
void Func311AE8(SvNpc* npc); // 0x00311AE8 (Thumb)
void Func3132E4(SvNpc* npc); // 0x003132E4 (Thumb)

// the slot ranges [start, end) of the room items of a villager (SvNpc::furniture) for the three values of Func3054B8,
// each for the room layouts below 49 and from 49 on (src/Sv/dSvNpcGifts.cpp)
extern const s8 s_NpcRoomItemRanges[3][2][2];
