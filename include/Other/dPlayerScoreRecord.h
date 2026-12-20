#pragma once

#include "decomp.h"

// (names are ours; purpose unknown) one of four records of 32 bytes at 0x009B4A2C, chosen by the low two bits of the word
// 0x0095362C. A sum over the players of the town (0x00758xxx) fills it with parts of its result: +0x04 the value of
// 0x003037DC, +0x0C the houses (SvPlayerHouse::CalcPaidAmount 0x00717010) and +0x10.. the badges
// (SvPlayerBadges::CalcScore 0x00716BB0).
struct PlayerScoreRecord {
    /* 0x00 */ u32 unk_0x0; // (the play time in hours * 10000, at most 20000000)
    /* 0x04 */ u32 unk_0x4;
    /* 0x08 */ u32 unk_0x8;
    /* 0x0C */ u32 houseScore; // the bells paid for the house
    /* 0x10 */ u32 badgeScore;
    /* 0x14 */ s32 goldBadges;   // the badges at gold
    /* 0x18 */ s32 silverBadges; // the badges at silver or gold
    /* 0x1C */ s32 bronzeBadges; // the badges at bronze or better
};
ASSERT_SIZE(PlayerScoreRecord, 0x20);

// (game code, not decompiled yet) the current record
PlayerScoreRecord* GetPlayerScoreRecord(); // 0x006C9D20
