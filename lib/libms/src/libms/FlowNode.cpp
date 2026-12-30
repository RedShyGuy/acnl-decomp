#include "libms/FlowNode.h"

namespace libms {

// 0x005B22C8 (name is ours)
libms::FlowNode::FlowNode(const LMS_FlowNode* node) : m_pNode(node)
{
}

// 0x00756AB4 (name is ours)
u32 libms::FlowNode::GetParam() const
{
    return m_pNode->param;
}

// 0x00756A84 (name is ours)
void libms::FlowNode::GetParams(u16* low, u16* high) const
{
    u32 param = m_pNode->param;
    *low = param;
    *high = param >> 16;
}

// 0x00756AA8 (name is ours)
u8 libms::FlowNode::GetKind() const
{
    return m_pNode->kind;
}

// 0x00756AC0 (name is ours)
// 0x00756AD0 (copy)
void libms::FlowNode::GetParam(u32* param) const
{
    *param = m_pNode->param;
}

} // namespace libms
