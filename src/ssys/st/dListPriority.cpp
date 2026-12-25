#include "ssys/st/dListPriority.h"

// (ListPriority has no out-of-line functions)

// 0x001263BC
bool ssys::st::ListPriority::InsertByPriority(ListNodePriorityBase* node)
{
    if (m_pFirst != NULL && node->IsBefore(m_pLast)) {
        ListNode* position = node->FindInsertPosition(m_pFirst);
        if (position != NULL) {
            Insert(position, node);
            return true;
        }
    }
    PushBack(node);
    return true;
}
