#pragma once

#include "decomp.h"
#include "libms/FlowNode.h"

namespace libms {

// RTTI N5libms13FlowNodeEntryE @ 0x008D2CB4
// vtable 0x00909118 (vptr 0x00909120), offset_to_top 0, 2 entries
class FlowNodeEntry : public FlowNode
{
public:
    explicit FlowNodeEntry(const FlowNode& node);
    // 0x005B21BC (deleting dtor)
    virtual ~FlowNodeEntry() {} // 0x005B21C0

    bool HasNext() const { return m_pNode->next != NONE; } // 0x00756960 (name is ours)
    u16 GetNext() const { return m_pNode->next; } // 0x0075697C (name is ours)
};
ASSERT_SIZE(FlowNodeEntry, 0x8);

} // namespace libms
