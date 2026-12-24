#pragma once

// The replies of the villagers to the letters of a player and the presents of the villagers (callees of AnswerPlayerLetters and
// PickVillagerGift in src/Sv/dSvNpcRequests.cpp; all names are ours).

#include "decomp.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvNpc.h"

// (SvNpcPlayerLetter, the letters of the player in SvNpcHomeHistory, is in Sv/dSvNpc.h)

// (Thumb; called through the veneer 0x0011419C) the four letters become empty (the word of g_Unknown88FC64)
void ClearPlayerLetters(SvNpcPlayerLetter* letters); // 0x001141A4 (Thumb)
// (Thumb) a present for a reply (by the shares of the town groups): furniture (35 %), a wallpaper (20 %), a carpet
// (20 %), clothes (15 %) or fruit (10 %), not the given item
SvFgName PickReplyPresent(const SvFgName* exclude); // 0x00105D08 (Thumb)

// (src/Sv/dSvNpcGifts2Thumb.cpp) the chance in percent of a present with the reply by the band of unk_0xB9_1 of the
// record (Func1141BC): [0] the kinds BD, MOVEIN, WINTER, LONG and RND, [1] the kind SHORT
extern const s32 s_ReplyPresentChances[2][6];
