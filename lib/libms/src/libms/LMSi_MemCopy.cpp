#include "libms/lms_Api.h"

extern "C" {

// 0x0015A454 (name is ours)
void LMSi_MemCopy(char* dst, const char* src, s32 size)
{
    for (s32 i = 0; i < size; i++)
    {
        dst[i] = src[i];
    }
}

} // extern "C"
