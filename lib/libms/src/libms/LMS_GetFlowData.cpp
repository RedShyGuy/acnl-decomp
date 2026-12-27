#include "libms/lms_Api.h"

extern "C" {

// the data of FLW3 at a byte offset
// 0x00159CB0 (name is ours)
const void* LMS_GetFlowData(LMS_FlowBinary* flow, s32 offset)
{
    const LMS_BinaryBlock* block = &flow->common.blocks[flow->flw3];
    if (offset >= 0 && block->size > static_cast<u32>(offset))
    {
        return block->data + offset;
    }
    return NULL;
}

} // extern "C"
