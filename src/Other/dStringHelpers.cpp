#include "Other/dStringHelpers.h"
#include "sead/seadSafeStringBase.h"

// 0x0071C460 (name is ours)
bool IsEqualString(const char* a, const char* b)
{
    return sead::SafeStringBase<char>(a).isEqual(sead::SafeStringBase<char>(b));
}

// 0x0071C518 (name is ours)
s32 CompareString(const char* a, const char* b, s32 n)
{
    return sead::SafeStringBase<char>(a).compare(sead::SafeStringBase<char>(b), n);
}
