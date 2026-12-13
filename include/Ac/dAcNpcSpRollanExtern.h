#pragma once

#include "decomp.h"

// Game functions that AcNpcSpRollan (Saharah) uses; their own code is not decompiled yet (names are ours).

// the action of the player actor of player is 20 (meaning unknown; the event 7 of Saharah waits until it ends)
bool Func5C1A44(u8 player); // 0x005C1A44
// the action of the player actor of player is 21 (meaning unknown; as Func5C1A44)
bool Func5C1AAC(u8 player); // 0x005C1AAC
// three u16 values of player (0x00A15B30 + player * 6; else an empty static; meaning unknown: Saharah's chance of her
// own wallpaper and carpet grows with the values 1 and 2)
const u16* Func700CE8(u8 player); // 0x00700CE8
// if the bit 2 of the second byte of 0x00AAEAD4 is set and value is not 0, value goes to the player actor (+0x5BE, u16);
// the bit is cleared (meaning unknown; Saharah passes AcNpcSpRollan::s_Params.unknown0 after the redecoration)
void Func5C4E10(u32 value); // 0x005C4E10
