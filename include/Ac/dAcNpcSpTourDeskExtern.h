#pragma once

#include "decomp.h"

// The functions of the game that Leilani (AcNpcSpTourDesk) calls (not decompiled yet; names after the addresses).

// (the choice of the return to the town: AcNpcSpTourDesk::TalkRecept writes TourStatus::returnChoice into 0x009535DC)
void Func32D4D0(bool value); // 0x0032D4D0
bool Func32D4C0(); // 0x0032D4C0
