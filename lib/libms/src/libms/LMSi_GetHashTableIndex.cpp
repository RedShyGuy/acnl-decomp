#include "libms/lms_Api.h"

extern "C" {

// the bucket of a label in the hash tables LBL1 and FEN1
// 0x0015A374 (name is ours)
u32 LMSi_GetHashTableIndex(const char* label, u32 bucketNum)
{
    u32 hash = 0;
    for (s32 i = 0;; i++)
    {
        s8 c = label[i];
        if (c == '\0')
        {
            break;
        }
        hash = hash * 0x492 + c;
    }
    return hash % bucketNum;
}

} // extern "C"
