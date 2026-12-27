#include "libms/lms_Api.h"

extern "C" {

// 0x00159A5C (name is ours)
void LMS_CloseFlow(LMS_FlowBinary* flow)
{
    if (flow->common.blocks != NULL)
    {
        LMSi_Free(flow->common.blocks);
    }
    LMSi_Free(flow);
}

} // extern "C"
