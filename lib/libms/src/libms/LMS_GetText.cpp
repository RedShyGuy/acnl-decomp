#include "libms/lms_Api.h"

extern "C" {

// TXT2: u32 textNum, u32 offset[textNum] (from the start of the block)
// 0x00159D9C | mk7dlp:bytes [tier A]
const void* LMS_GetText(LMS_MessageBinary* message, s32 index)
{
    if (message->txt2 == -1)
    {
        return NULL;
    }
    const u8* data = message->common.blocks[message->txt2].data;
    if (*reinterpret_cast<const s32*>(data) <= index)
    {
        return NULL;
    }
    // the offsets of the texts follow their count
    u32 offset = sizeof(s32);
    offset += index * sizeof(u32);
    return data + *reinterpret_cast<const u32*>(data + offset);
}

// (inlines LMS_GetText in the original, so both were compiled together)
// 0x00159DE0 (name is ours)
const void* LMS_GetTextByLabel(LMS_MessageBinary* message, const char* label)
{
    s32 index = LMS_GetTextIndexByLabel(message, label);
    return index < 0 ? NULL : LMS_GetText(message, index);
}

} // extern "C"
