#include "libms/lms_Api.h"

extern "C" {

// 0x00159F38 (name is ours)
LMS_FlowBinary* LMS_InitFlow(const void* data)
{
    LMS_FlowBinary* flow = static_cast<LMS_FlowBinary*>(LMSi_Allocate(sizeof(LMS_FlowBinary)));
    flow->common.data = static_cast<const u8*>(data);
    LMSi_AnalyzeMessageHeader(&flow->common, "MsgFlwBn");
    flow->flw3 = LMSi_SearchBlockByName(&flow->common, "FLW3");
    flow->fen1 = LMSi_SearchBlockByName(&flow->common, "FEN1");
    flow->ref1 = LMSi_SearchBlockByName(&flow->common, "REF1");
    return flow;
}

} // extern "C"
