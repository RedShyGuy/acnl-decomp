#pragma once

#include "decomp.h"

// The meow coupons of the mini games (names are ours): the coupons go into a slot of SvPlayerMeowCoupons::unk_0x8
// (at most 99999) that SvPlayerMeowCoupons::Func2BF528 adds to the meow coupons, only for a current player with
// SvPlayerFlags::unk_0x2B_5.

// into slot 3 (imported by ModuleMiniGame0; false: not added)
bool AddMiniGame0MeowCoupons(u32 coupons); // 0x00180AD4
// into slot 4 once for each goal (0..6, 11, 12; a bit of SvPlayerUnk8F77 0x1F.1..0x1F.7 / 0x20.4 / 0x20.5; imported by
// ModuleMiniGame1; false: not added, the goal was reached before or is unknown)
bool AddMiniGame1MeowCoupons(u32 coupons, u32 goal); // 0x00180B24

// (not about meow coupons; in the same code) the values 0x12.0 .. 0x1A.3 of SvPlayerUnk8F77 of the current player get
// their start values (0; the 8- and 9-bit ones all bits set; imported by ModuleIndoor and ModuleSummer)
void ResetCurrentPlayerUnk8F77Values12(); // 0x0018D558
