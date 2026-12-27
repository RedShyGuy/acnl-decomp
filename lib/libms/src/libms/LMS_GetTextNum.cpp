#include "libms/lms_Api.h"

extern "C" {

// 0x00159F1C (name is ours)
s32 LMS_GetTextNum(LMS_MessageBinary* message)
{
    if (message->txt2 == -1)
    {
        return -1;
    }
    return *reinterpret_cast<const s32*>(message->common.blocks[message->txt2].data);
}

} // extern "C"
