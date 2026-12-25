#include "libms/FlowNode.h"

namespace libms {

// 0x005B22C8 (name is ours)
libms::FlowNode::FlowNode(const LMS_FlowNode* node) : m_pNode(node)
{
}

// 0x005B22E0
// 0x005B22DC (deleting dtor)
libms::FlowNode::~FlowNode()
{
    // empty (in the original too)
}

// 0x00756AB4 (name is ours)
u32 libms::FlowNode::GetParam() const
{
    return m_pNode->param;
}

// 0x00756988 (name is ours)
// 0x007569C8 (copy)
u16 libms::FlowNode::GetId() const
{
    return m_pNode->value;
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

} // namespace libms
