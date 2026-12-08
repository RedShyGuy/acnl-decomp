#pragma once

#include "decomp.h"

enum TourName : s32;

// The functions of the game that BsTelop calls (not decompiled yet; names after the addresses).

// what the own player does, so that a telop asks for something else (0: nothing, 1: a window is open, 2: a conversation,
// 4: in the boat)
s32 Func5C96F0(bool flag); // 0x005C96F0
// the index of the name of a tour in STR_Tour_name
u32 Func6C5E18(TourName tour); // 0x006C5E18
// the object at 0x0095488C / a state of it (bits 2..5 of its first byte at least 3; meaning unknown)
void* Func282284(); // 0x00282284
bool Func71F6A0(const void* object); // 0x0071F6A0
