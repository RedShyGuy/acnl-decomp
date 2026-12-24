#include "ssys/st/dListNode.h"

namespace ssys {
namespace st {
// 0x00133B64
ssys::st::ListNode::ListNode() : m_pPrev(NULL), m_pNext(NULL)
{
}

// 0x0056BF98 slot 0x00
// 0x0056BF94 (deleting dtor)
ssys::st::ListNode::~ListNode()
{
    // empty (in the original too)
}

} // namespace st
} // namespace ssys
