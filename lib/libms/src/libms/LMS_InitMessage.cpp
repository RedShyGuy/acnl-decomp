#include "libms/lms_Api.h"

extern "C" {

// 0x00159FC0 (name is ours)
LMS_MessageBinary* LMS_InitMessage(const void* data)
{
    LMS_MessageBinary* message = static_cast<LMS_MessageBinary*>(LMSi_Allocate(sizeof(LMS_MessageBinary)));
    message->common.data = static_cast<const u8*>(data);
    LMSi_AnalyzeMessageHeader(&message->common, "MsgStdBn");
    message->lbl1 = LMSi_SearchBlockByName(&message->common, "LBL1");
    message->txt2 = LMSi_SearchBlockByName(&message->common, "TXT2");
    message->atr1 = LMSi_SearchBlockByName(&message->common, "ATR1");
    message->ato1 = LMSi_SearchBlockByName(&message->common, "ATO1");
    message->tsy1 = LMSi_SearchBlockByName(&message->common, "TSY1");
    return message;
}

} // extern "C"
