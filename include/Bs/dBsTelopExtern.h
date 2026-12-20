#pragma once

#include "decomp.h"

class NpcNetShareInfo;
enum TourName : s32;

// The functions of the game that BsTelop calls (not decompiled yet; names after the addresses).

// the index of the name of a tour in STR_Tour_name
u32 Func6C5E18(TourName tour); // 0x006C5E18
