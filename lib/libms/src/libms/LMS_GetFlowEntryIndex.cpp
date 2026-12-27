#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// the node of an entry point by its label (FEN1)
// 0x00159BCC (name is ours)
s32 LMS_GetFlowEntryIndex(LMS_FlowBinary* flow, const char* label)
{
    if (flow->fen1 == -1)
    {
        return LMS_ERROR_NO_ENTRY_LABELS;
    }
    s32 length = LMSi_GetLength(label);
    return LMSi_FindLabel(&flow->common.blocks[flow->fen1], label, length);
}

} // extern "C"
