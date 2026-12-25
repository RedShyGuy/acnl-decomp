#include "ssys/st/dList.h"

namespace ssys {
namespace st {
// 0x0012651C
ssys::st::List::List() : m_pFirst(NULL), m_pLast(NULL)
{
}

// links node in front of before (an empty list gets before itself, as in the original)
// 0x0056BEC0 (name is ours)
void ssys::st::List::Insert(ListNode* before, ListNode* node)
{
    if (m_pFirst == NULL) {
        m_pFirst = before;
        m_pLast = before;
        before->m_pPrev = NULL;
        m_pFirst->m_pNext = NULL;
        return;
    }
    if (m_pFirst == before) {
        if (node->m_pNext != NULL || node->m_pPrev != NULL) {
            return;
        }
        before->m_pPrev = node;
        node->m_pNext = m_pFirst;
        m_pFirst = node;
        node->m_pPrev = NULL;
        return;
    }
    node->m_pPrev = before->m_pPrev;
    node->m_pNext = before;
    before->m_pPrev = node;
    if (node->m_pPrev != NULL) {
        node->m_pPrev->m_pNext = node;
    }
}

// puts an unlinked node in front
// 0x0056BF38 (name is ours)
void ssys::st::List::PushFront(ListNode* node)
{
    if (node->m_pNext != NULL || node->m_pPrev != NULL) {
        return;
    }
    if (m_pFirst == NULL) {
        m_pFirst = node;
        m_pLast = node;
        node->m_pPrev = NULL;
        m_pFirst->m_pNext = NULL;
        return;
    }
    m_pFirst->m_pPrev = node;
    node->m_pNext = m_pFirst;
    m_pFirst = node;
    node->m_pPrev = NULL;
}

// 0x0056BF90 slot 0x00
// 0x0056BF8C (deleting dtor)
ssys::st::List::~List()
{
    // empty (in the original too)
}

// 0x0013F860
void ssys::st::List::PushBack(ListNode* node)
{
    if (node->m_pNext != NULL || node->m_pPrev != NULL) {
        return;
    }
    if (m_pFirst == NULL) {
        m_pFirst = node;
        m_pLast = node;
        node->m_pPrev = NULL;
        m_pFirst->m_pNext = NULL;
        return;
    }
    m_pLast->m_pNext = node;
    node->m_pPrev = m_pLast;
    m_pLast = node;
    node->m_pNext = NULL;
}

// 0x0013F72C
void ssys::st::List::Erase(ListNode* node)
{
    ListNode* prev = node->m_pPrev;
    ListNode* next = node->m_pNext;
    if (prev == NULL && next == NULL) {
        // the only node (or not in the list)
        if (m_pFirst == node && m_pLast == node) {
            m_pFirst = NULL;
            m_pLast = NULL;
        }
        return;
    }
    if (prev != NULL) {
        prev->m_pNext = next;
    } else if (m_pFirst == node) {
        m_pFirst = next;
    }
    if (next != NULL) {
        next->m_pPrev = prev;
    } else if (m_pLast == node) {
        m_pLast = prev;
    }
    node->m_pPrev = NULL;
    node->m_pNext = NULL;
}

// 0x00133B34
void ssys::st::List::Clear()
{
    ListNode* node = m_pFirst;
    while (node != NULL) {
        ListNode* next = node->m_pNext;
        node->m_pNext = NULL;
        node->m_pPrev = NULL;
        node = next;
    }
    m_pFirst = NULL;
    m_pLast = NULL;
}

// 0x00139764
bool ssys::st::List::Contains(const ListNode* node) const
{
    if (node == NULL) {
        return false;
    }
    for (ListNode* it = m_pFirst; it != NULL; it = it->m_pNext) {
        if (it == node) {
            return true;
        }
    }
    return false;
}

} // namespace st
} // namespace ssys
