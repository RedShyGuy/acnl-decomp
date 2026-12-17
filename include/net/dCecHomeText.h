#pragma once

#include "decomp.h"

struct SvPlayer;
namespace script {
class IWord;
} // namespace script

// the text index of the Str list "HOME" with the name (Phrase::SetWord2B4) and the town (SetWord2BC) of the player
// inserted, copied into out (the callers 0x0017CA00 / 0x005D0338 build StreetPass messages with the indices 1 and 2;
// name is ours)
void ReadHomeText(const SvPlayer* player, u32 index, script::IWord* out); // 0x0016DF2C
