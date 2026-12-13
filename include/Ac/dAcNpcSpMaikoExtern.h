#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// Game functions and globals that AcNpcSpMaiko (Katie) uses; their own code is not decompiled yet (names are ours).

// the square of the distance in x and z between a and b (an inline function of a header: its copy in the shared code
// has 34 callers, also AcPlayer)
f32 GetDistanceSquaredXZ(const nn::math::VEC3_* a, const nn::math::VEC3_* b); // 0x00750E50
// the structure at the unit of a packed id (the low byte x, the high byte z; field: unknown, 0 here); 252: none
u8 Func2405E4(u32 id, u32 field); // 0x002405E4
// the action of the player actor of player is 43 (meaning unknown; Katie's station states wait for it)
bool Func5C3420(u8 player); // 0x005C3420
// (demo order 14) moves the player actor of player to position (Katie: next to her after the talk)
void Func5C1BEC(const nn::math::VEC3* position, u32 a, bool b, u32 c, u8 player); // 0x005C1BEC

// two flags of the train station (also written by the packet handlers 0x187xxx and by netgame 0x6144xx):
// g_Unknown951304: the ticket falls out of the train (STATE_TRAIN_TICKET), g_Unknown951305: Katie waits at the door of
// the train (STATE_TRAIN_TURN sets it, STATE_TRAIN_UNKNOWN_16 clears it)
extern u8 g_Unknown951304;
extern u8 g_Unknown951305;
