#include "libms/lms_Api.h"

extern "C" {

// 0x0015A080 (name is ours)
LMS_ProjectBinary* LMS_InitProject(const void* data)
{
    LMS_ProjectBinary* project = static_cast<LMS_ProjectBinary*>(LMSi_Allocate(sizeof(LMS_ProjectBinary)));
    project->common.data = static_cast<const u8*>(data);
    LMSi_AnalyzeMessageHeader(&project->common, "MsgPrjBn");
    project->clr1 = LMSi_SearchBlockByName(&project->common, "CLR1");
    project->clb1 = LMSi_SearchBlockByName(&project->common, "CLB1");
    project->ati2 = LMSi_SearchBlockByName(&project->common, "ATI2");
    project->alb1 = LMSi_SearchBlockByName(&project->common, "ALB1");
    project->ali2 = LMSi_SearchBlockByName(&project->common, "ALI2");
    project->tgg2 = LMSi_SearchBlockByName(&project->common, "TGG2");
    project->tag2 = LMSi_SearchBlockByName(&project->common, "TAG2");
    project->tgp2 = LMSi_SearchBlockByName(&project->common, "TGP2");
    project->tgl2 = LMSi_SearchBlockByName(&project->common, "TGL2");
    project->syl3 = LMSi_SearchBlockByName(&project->common, "SYL3");
    project->slb1 = LMSi_SearchBlockByName(&project->common, "SLB1");
    project->cti1 = LMSi_SearchBlockByName(&project->common, "CTI1");
    return project;
}

} // extern "C"
