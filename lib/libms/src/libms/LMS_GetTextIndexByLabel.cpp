#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// 0x00159E3C (name is ours)
s32 LMS_GetTextIndexByLabel(LMS_MessageBinary* message, const char* label)
{
    if (message->lbl1 == -1)
    {
        return LMS_ERROR_NO_LABELS;
    }
    s32 length = LMSi_GetLength(label);
    return LMSi_FindLabel(&message->common.blocks[message->lbl1], label, length);
}

} // extern "C"
