#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Sv/dSvCommon.h"

namespace script {
template <u32 N>
class WordFix;
} // namespace script

// The parts of the game that BsBalloonChat uses (not decompiled yet; names after the addresses).

// (the balloons are hidden while one is set)
extern void* g_pUnknown951068;
extern u8 g_Unknown950D90;
// the actor of the player is there and shown (AcPlayer + 0x1A9)
bool Func5C339C(u8 player); // 0x005C339C
// the place where the ground of the curved world is seen from position (meaning not sure)
void Func52E6E4(nn::math::VEC3* out, const nn::math::VEC3* position); // 0x0052E6E4
// the name of a special character by its model
void Func56E5BC(script::WordFix<9>* word, const char* model); // 0x0056E5BC
// the name of a special character by its number (STR_SPNpc_name; name is ours)
void GetSpecialNpcName(script::IWord* word, u32 number); // 0x0056E590
// compares two times (above 0: other is later)
s32 Func75A62C(const SvTime* time, const SvTime* other); // 0x0075A62C
