#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"

// The parts of the game that BsTimeBelWindow uses (not decompiled yet; names after the addresses, Thumb code with the odd
// address).

// the number of the weeds left in the town (MODE_WEED)
s32 Func114B08(); // 0x00114B09
// the number of the game coins of the player (BsTimeBelWindow::MONEY_KIND_GAME_COINS)
u32 Func6C9D58(); // 0x006C9D58
// the date of the hide-and-seek of the save data (GardenPlus + 0x40690; the flag: meaning unknown)
nn::fnd::DateTimeParameters Func757AF4(const void* data, bool flag); // 0x00757AF4
