#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// 0x0095F0E0
LMSi_MemFuncTable LMSi_MemFuncs;

// 0x00135F50 (name is ours)
void LMS_SetMemFuncs(LMS_AllocFunc alloc, LMS_FreeFunc free)
{
    LMSi_MemFuncs.alloc = alloc;
    LMSi_MemFuncs.free = free;
}

} // extern "C"
