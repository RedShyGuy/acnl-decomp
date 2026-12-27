#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// 0x0015A3B4 (name is ours)
void* LMSi_Allocate(u32 size)
{
    return LMSi_MemFuncs.alloc(size);
}

} // extern "C"
