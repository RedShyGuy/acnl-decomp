#include "libms/lms_Api.h"

extern "C" {

// 0x0015A30C (name is ours)
LMS_BinaryBlock* LMSi_GetBlock(LMS_Binary* binary, const char* tag)
{
    for (s32 i = 0; i < binary->blockNum; i++)
    {
        if (LMSi_MemCmp(binary->blocks[i].tag, tag, 4))
        {
            return &binary->blocks[i];
        }
    }
    return NULL;
}

} // extern "C"
