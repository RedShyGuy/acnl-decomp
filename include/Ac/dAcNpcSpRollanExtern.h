#pragma once

#include "decomp.h"

// Game functions that AcNpcSpRollan (Saharah) uses; their own code is not decompiled yet (names are ours).

// three u16 values of player (0x00A15B30 + player * 6; else an empty static; meaning unknown: Saharah's chance of her
// own wallpaper and carpet grows with the values 1 and 2)
const u16* Func700CE8(u8 player); // 0x00700CE8
