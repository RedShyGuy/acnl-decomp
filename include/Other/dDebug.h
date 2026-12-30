#pragma once

// Debug code of the game that is an empty statement in the release build (name is ours). Its content is
// unknown; only its trace is left: ARMCC keeps the vptr store of a destructor whose body has a statement,
// even one that makes no code (the same as NEX_DEBUG_ONLY of nex).
#define GAME_DEBUG_ONLY() (void)0
