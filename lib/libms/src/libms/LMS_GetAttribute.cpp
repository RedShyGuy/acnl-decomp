#include "libms/lms_Api.h"

extern "C" {

// ATR1: u32 attributeNum, u32 attributeSize, the attributes
// 0x00159A84 (name is ours)
const void* LMS_GetAttribute(LMS_MessageBinary* message, s32 index)
{
    const u8* data = message->common.blocks[message->atr1].data;
    return data + *reinterpret_cast<const u32*>(data + 4) * index + 8;
}

} // extern "C"
