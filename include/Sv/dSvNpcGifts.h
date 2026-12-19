#pragma once

// The item lists of a villager around the items it puts into its house (Thumb helpers of Func5B81BC/Func5B8CE4 in
// Sv/dSvNpcRequests.h; all names are ours). SvNpc::unk_0x8C6[4] is a list of four items (empty ones last) the
// villager has got and may put into its room, SvNpc::unk_0x8D6[4] a list of four items the villager has taken out
// of its room (the oldest one goes when a fifth comes). Functions that callers already declare are declared in their
// headers (Ac/dAcNpcNml_TalkRcptExtern.h: Func118CB4, Func11262C, Func113D14; Sv/dSvInsectConventionExtern.h: BitSet32).

#include "decomp.h"
#include "Sv/dSvNpc.h"


// the slot ranges [start, end) of the room items of a villager (SvNpc::furniture) for the three values of Func3054B8,
// each for the room layouts below 49 and from 49 on (src/Sv/dSvNpcGifts.cpp)
extern const s8 s_NpcRoomItemRanges[3][2][2];
