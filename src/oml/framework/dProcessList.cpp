#include "oml/framework/dProcessManager.h"

namespace oml {
namespace framework {
// 0x00521408 (name is ours)
bool oml::framework::ProcessManager::List::PushFront(ListNode* node)
{
    if (node == NULL) {
        return false;
    }
    if (m_pHead != NULL) {
        m_pHead->prev = node;
        node->next = m_pHead;
    } else {
        m_pTail = node;
    }
    m_pHead = node;
    return true;
}

// 0x00521438 (name is ours)
bool oml::framework::ProcessManager::List::Remove(ListNode* node)
{
    if (node == NULL) {
        return false;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else if (m_pHead == node) {
        m_pHead = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else if (m_pTail == node) {
        m_pTail = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
    return true;
}

// 0x005214A0 (name is ours)
bool oml::framework::ProcessManager::List::PushBack(ListNode* node)
{
    if (node == NULL) {
        return false;
    }
    if (m_pTail != NULL) {
        m_pTail->next = node;
        node->prev = m_pTail;
    } else {
        m_pHead = node;
    }
    m_pTail = node;
    return true;
}

bool oml::framework::ProcessManager::List::Insert(ListNode* node, ListNode* prev)
{
    if (prev == NULL) {
        return PushFront(node);
    }
    if (node == NULL) {
        return false;
    }
    node->next = prev->next;
    node->prev = prev;
    prev->next = node;
    if (node->next != NULL) {
        node->next->prev = node;
    } else {
        m_pTail = node;
    }
    return true;
}

// 0x005214D0 (name is ours)
bool oml::framework::ProcessManager::List::InsertSorted(ListNode* node)
{
    ListNode* last = m_pHead;
    if (node == NULL) {
        return false;
    }
    if (last == NULL) {
        return PushBack(node);
    }
    if (last->GetPriority() > node->GetPriority()) {
        return PushFront(node);
    }
    while (last->GetNext() != NULL && last->GetNext()->GetPriority() <= node->GetPriority()) {
        last = last->GetNext();
    }
    return Insert(node, last);
}

ProcessManager::ListNode* oml::framework::ProcessManager::List::GetHead() const
{
    return m_pHead;
}

// 0x00521600 (name is ours)
oml::framework::ProcessManager::List::List() : m_pHead(NULL), m_pTail(NULL)
{
}
} // namespace framework
} // namespace oml
