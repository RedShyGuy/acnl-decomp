#pragma once

#include "decomp.h"
#include "Sv/dSvCommon.h"

// The letters the player sends to the players of the other towns (netgame::PACKET 74, the code at 0x001BB568..
// 0x001BC1E8 that is not decompiled yet). Names are ours.

struct TownMailSendState
{
    // the bits of flags
    enum Flag : u32 {
        FLAG_SENT = 1 << 7, // OnTownMailSent ran
    };

    // (the static initializer clears only the mask)
    TownMailSendState() : letterMask(0) {}

    u16 letterMask; // 0x0 the letters to send (one bit per SvPlayer::letters)
    u8 _2[2];
    u32 flags;      // 0x4 Flag
    u32 state;      // 0x8 the step of the code at 0x001BB7A8 (0..4)
    u32 unkC;       // 0xC (the code at 0x001BB780 writes it)
};
ASSERT_SIZE(TownMailSendState, 0x10);

// a time of the code at 0x001BB6E4 / 0x001BB92C (meaning unknown)
extern SvTime g_TownMailTime;
extern TownMailSendState g_TownMailSendState;

// the letters of letterMask were sent: at the Post Office (with a player of the console) a letter with an attached item
// counts for the initiative PayItForward when the own save is valid, and every one for the census; each letter whose
// body has 10 or more characters counts for the badge value SV_BADGE_VALUE_LETTERS; the letters are cleared from the
// mailbox of the current player and from the mask
void OnTownMailSent(); // 0x0016FFEC
