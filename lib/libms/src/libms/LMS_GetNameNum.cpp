#include "libms/lms_Api.h"

extern "C" {

// CTI1: u32 nameNum, u32 offset[nameNum] of the strings (from the start of the block)
// 0x00159BA8 (name is ours)
s32 LMS_GetNameNum(LMS_ProjectBinary* project)
{
    if (project->cti1 == -1)
    {
        return -1;
    }
    return *reinterpret_cast<const s32*>(project->common.blocks[project->cti1].data);
}

} // extern "C"
