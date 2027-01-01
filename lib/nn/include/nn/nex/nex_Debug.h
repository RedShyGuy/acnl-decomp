#pragma once

// Debug code of nex that is an empty statement in the release build (name is ours). Its content is
// unknown; only its trace is left: ARMCC keeps the vptr store of a destructor whose body has a
// statement, even one that makes no code.
#define NEX_DEBUG_ONLY() (void)0

// An assertion of nex, empty in the release build. ARMCC does not move a store over it.
#define NEX_ASSERT(condition) \
    do {                      \
    } while (0)
