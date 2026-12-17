#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

// The letter papers that the villagers write on (names are ours).

// the papers of each personality and their numbers (dNpcLetterPaperTables.cpp)
extern const u32 s_LetterPaperCounts[];
extern const u16* s_LetterPaperTables[];

// a random letter paper of the papers of the personality of a villager (Func2FE510; 0..7), otherwise
// NAME_BUTTERFLY_PAPER
SvFgName GetLetterPaperOfPersonality(u32 personality); // 0x0017EEEC
