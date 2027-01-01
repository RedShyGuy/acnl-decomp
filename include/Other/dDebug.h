#pragma once

#include "decomp.h"

namespace sead {
template <typename T>
class SafeStringBase;
} // namespace sead

// Debug code of the game that is an empty statement in the release build (name is ours). Its content is
// unknown; only its trace is left: ARMCC keeps the vptr store of a destructor whose body has a statement,
// even one that makes no code (the same as NEX_DEBUG_ONLY of nex).
#define GAME_DEBUG_ONLY() (void)0

// Debug output of the message a script is about to show: the file in the directory and the number of its label. Empty in
// the release build: armlink removed the calls and the body, the arguments are left (name is ours).
void DebugTraceMessage(const sead::SafeStringBase<char>& file, const char* directory, s32 label);
