#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvCommon.h"

struct SvPlayer;
struct PlayerOwnWork;

// (game code, not decompiled yet; names are ours) the functions that BsGrowUp calls
// while one of them is true, the demo of the new day is not over (the object 0x00976400)
bool Func566B88(); // 0x00566B88
bool Func566BC0(); // 0x00566BC0
// (game code in dHelpers30.cpp; names after the addresses) the work of the own player (g_PlayerWork.own) and its
// player (pPlayer; NULL: none)
PlayerOwnWork* Func3091E4(); // 0x003091E4
SvPlayer* Func3091F0(PlayerOwnWork* work); // 0x003091F0
// value % 10
s32 Func3055A4(s32 value); // 0x003055A4
// (Thumb) the update of the field of the new day
void Func114E28(); // 0x00114E28
// the sign of the difference: a date - a time / the current time - a time (-1, 0, 1)
s32 Func75A5D8(const SvTime* time, const nn::fnd::DateTimeParameters* date); // 0x0075A5D8
s32 Func316C28(const SvTime* time); // 0x00316C28
// the time of a date
SvTime Func31285C(const nn::fnd::DateTimeParameters* date); // 0x0031285C
