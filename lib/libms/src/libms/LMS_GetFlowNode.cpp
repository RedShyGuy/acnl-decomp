#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// (LMS_GetBranchCases inlines this function in the original, so both were compiled together)
// 0x00159D6C (name is ours)
const LMS_FlowNode* LMS_GetFlowNode(LMS_FlowBinary* flow, s32 index)
{
    if (flow->flw3 == -1)
    {
        return NULL;
    }
    const LMS_BinaryBlock* blocks = flow->common.blocks;
    return reinterpret_cast<const LMS_FlowNode*>(blocks[flow->flw3].data + 0x10) + index;
}

// the targets of the cases of a branch node
// 0x00159AA8 (name is ours)
const u16* LMS_GetBranchCases(LMS_FlowBinary* flow, s32 index)
{
    s32 nodeNum = LMSi_GetFlowNodeNum(flow);
    const LMS_BinaryBlock* block = &flow->common.blocks[flow->flw3];
    const LMS_FlowNode* node = LMS_GetFlowNode(flow, index);
    if (node == NULL || node->type != LMS_FLOW_NODE_BRANCH)
    {
        return NULL;
    }
    // the case tables follow the nodes
    return reinterpret_cast<const u16*>(block->data + 0x10 + nodeNum * sizeof(LMS_FlowNode)) + node->branchIndex;
}

} // extern "C"
