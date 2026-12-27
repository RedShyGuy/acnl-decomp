#include "libms/lms_Api.h"

extern "C" {

// 0x00159B64 (name is ours)
const char* LMS_GetName(LMS_ProjectBinary* project, s32 index)
{
    if (project->cti1 == -1)
    {
        return NULL;
    }
    const u8* data = project->common.blocks[project->cti1].data;
    if (*reinterpret_cast<const s32*>(data) <= index)
    {
        return NULL;
    }
    // the offsets of the names follow their count
    u32 offset = sizeof(s32);
    offset += index * sizeof(u32);
    return reinterpret_cast<const char*>(data + *reinterpret_cast<const u32*>(data + offset));
}

} // extern "C"
