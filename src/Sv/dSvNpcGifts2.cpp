// The data of the replies of the villagers to the letters of a player (Sv/dSvNpcGifts2.h; a file of its own, otherwise
// GCC folds the table into AnswerPlayerLetters).

#include "Sv/dSvNpcGifts2.h"

// 0x0088FE00
extern const s32 s_ReplyPresentChances[2][6] = {
    {60, 50, 40, 30, 30, 30},
    {30, 20, 10, 5, 5, 5},
};
