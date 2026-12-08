#pragma once

#include "decomp.h"

// The parts of the game that BsNameWindow uses (not decompiled yet; names after the addresses).

// the exhibition room of the museum whose name is typed
extern u32 g_Unknown94EFB4;
// the name of an exhibition room (its data + 0xB74)
const char16* Func70CCE8(const s8* room); // 0x0070CCE8
