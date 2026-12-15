#pragma once

#include "decomp.h"

class NpcNetShareInfo;
enum TourName : s32;

// The functions of the game that BsTelop calls (not decompiled yet; names after the addresses).

// the index of the name of a tour in STR_Tour_name
u32 Func6C5E18(TourName tour); // 0x006C5E18
// a state of NpcNetShareInfo (bits 2..5 of its first byte at least 3; meaning unknown)
bool Func71F6A0(const NpcNetShareInfo* info); // 0x0071F6A0
