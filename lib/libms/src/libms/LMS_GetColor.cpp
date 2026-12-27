#include "libms/lms_Api.h"

extern "C" {

// CLR1: u32 colorNum, RGBA colors
// 0x00159B04 (name is ours)
s32 LMS_GetColor(LMS_ProjectBinary* project, s32 index, u8* rgba)
{
    if (project->clr1 == -1)
    {
        return LMS_ERROR_NO_COLORS;
    }
    const u8* data = project->common.blocks[project->clr1].data;
    if (*reinterpret_cast<const s32*>(data) <= index)
    {
        return LMS_ERROR_NOT_FOUND;
    }
    // the colors follow their count
    u32 offset = sizeof(s32);
    offset += index * 4;
    const u8* color = data + offset;
    rgba[0] = color[0];
    rgba[1] = color[1];
    rgba[2] = color[2];
    rgba[3] = color[3];
    return 0;
}

} // extern "C"
