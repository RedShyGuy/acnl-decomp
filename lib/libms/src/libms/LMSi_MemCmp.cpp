#include "libms/lms_Api.h"

extern "C" {

// 1 if the first size bytes are equal
// 0x0015A3C4 (name is ours)
s32 LMSi_MemCmp(const char* a, const char* b, s32 size)
{
    for (s32 i = 0; i < size; i++)
    {
        if (static_cast<s8>(a[i]) != static_cast<s8>(b[i]))
        {
            return 0;
        }
    }
    return 1;
}

} // extern "C"
