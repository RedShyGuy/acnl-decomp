#include "libms/FlowNodeBranch.h"

namespace libms {

// the node as its type (a copy of the generic node)
// 0x005B21F0 (name is ours)
libms::FlowNodeBranch::FlowNodeBranch(const FlowNode& node) : FlowNode(node)
{
}

// 0x005B2218
// 0x005B2214 (deleting dtor)
libms::FlowNodeBranch::~FlowNodeBranch()
{
    // empty (in the original too)
}

// 0x007569BC (name is ours)
u16 libms::FlowNodeBranch::GetCaseNum() const
{
    return m_pNode->value2;
}

// the condition of the branch
// 0x007569C8 (name is ours)
u16 libms::FlowNodeBranch::GetId() const
{
    return m_pNode->value;
}

} // namespace libms
