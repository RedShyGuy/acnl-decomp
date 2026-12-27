#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// 0x0013DE04 (name is ours)
void LMSi_Free(void* ptr)
{
    LMSi_MemFuncs.free(ptr);
}

} // extern "C"
