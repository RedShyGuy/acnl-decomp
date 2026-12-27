#include "libms/lms_Api.h"

extern "C" {

// 0x0015A498 (name is ours)
s32 LMSi_SearchBlockByName(LMS_Binary* binary, const char* tag)
{
    for (u16 i = 0; i < binary->blockNum; i++)
    {
        if (LMSi_MemCmp(binary->blocks[i].tag, tag, 4))
        {
            return i;
        }
    }
    return -1;
}

} // extern "C"
