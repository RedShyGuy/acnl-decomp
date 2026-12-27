#include "libms/lms_Api.h"

extern "C" {

// 0x0013A574 (name is ours)
void LMS_CloseMessage(LMS_MessageBinary* message)
{
    if (message->common.blocks != NULL)
    {
        LMSi_Free(message->common.blocks);
    }
    LMSi_Free(message);
}

} // extern "C"
