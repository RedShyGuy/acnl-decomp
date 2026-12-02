#include "Sv/dSvPlayer.h"

// The reactions of the player (SvEmoticons); the other functions of the area 0x0024E2B4.. are not written yet
// (Func24E2B4/Func24E2D0 also set the page byte behind the 40 slots, SvPlayer::emotePage).

// the ids of the reactions in the order of the reaction list (STR_Emoticon has the names at id - 1)
// 0x008902A4
const u8 SvEmoticons::s_ReactionIds[0x28] = {
    1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 16, 17, 18, 19, 20, 21,
    22, 23, 24, 25, 26, 27, 28, 29, 30, 32, 33, 36, 38, 39, 40, 41, 42, 43, 44, 46,
};

// 0x0024E35C (name is ours)
void SvEmoticons::Swap(u32 a, u32 b)
{
    const u8 second = emoticons[b];
    const u8 first = emoticons[a];
    emoticons[a] = second;
    emoticons[b] = first;
}
