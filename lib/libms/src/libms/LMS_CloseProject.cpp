#include "libms/lms_Api.h"

extern "C" {

// (armlink replaced the tail call to LMSi_Free by a nop: the function falls into it)
// 0x0013DDE4 (name is ours)
void LMS_CloseProject(LMS_ProjectBinary* project)
{
    if (project->common.blocks != NULL)
    {
        LMSi_Free(project->common.blocks);
    }
    LMSi_Free(project);
}

} // extern "C"
