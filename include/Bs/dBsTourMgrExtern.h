#pragma once

#include "decomp.h"

// Game functions and data that BsTourMgr uses but that are not decompiled yet (names are ours, FuncXXXXXX while their
// purpose is unknown).

// a state of the hide-and-seek tour in ModuleTour (a data import of the module, ModuleTour .data +0x10; BsTourMgr sets
// the byte at +4 to 1 at STATE_PLAY and to 2 at STATE_FINISH)
struct ModuleTourHideAndSeekState
{
    u8 _unk0[4];
    u8 state; // 0x4
};
extern ModuleTourHideAndSeekState g_ModuleTourHideAndSeekState;
// (ModuleTour +0x2978) the start of the hide-and-seek tour
void Func150440(ModuleTourHideAndSeekState* state); // 0x00150440 (ModuleTour +0x002978)

// the year of the island of the tour data (TourData, the part from m_Seed on)
s8 Func76F744(const u32* part); // 0x0076F744
// (meanings unknown)
void Func1E6384(); // 0x001E6384
void Func293184(s8 value); // 0x00293184
void Func290B40(); // 0x00290B40
// the seconds left on the tour
s32 Func2935A0(); // 0x002935A0
