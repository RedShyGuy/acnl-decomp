#pragma once

#include "decomp.h"

// String helpers of the game over sead::SafeString (inline functions with copies in the collection of inline functions;
// names are ours).

// the two strings are equal (sead::SafeString::isEqual)
bool IsEqualString(const char* a, const char* b); // 0x0071C460
// the order of the two strings in their first n characters at most (sead::SafeString::compare; only ModuleAmiiboCamera
// calls it)
s32 CompareString(const char* a, const char* b, s32 n); // 0x0071C518
