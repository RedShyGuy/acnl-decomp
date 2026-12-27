#include "libms/lms_Api.h"

extern "C" {

// (armlink replaced the tail call by a nop: the function falls into LMSi_GetBlock)
// 0x0015A308 (name is ours)
LMS_BinaryBlock* LMS_GetBlock(LMS_Binary* binary, const char* tag)
{
    return LMSi_GetBlock(binary, tag);
}

} // extern "C"
