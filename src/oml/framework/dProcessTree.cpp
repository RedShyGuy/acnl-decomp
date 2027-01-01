#include "oml/framework/dProcessManager.h"

namespace oml {
namespace framework {
// 0x00522190 (name is ours)
bool oml::framework::ProcessManager::Tree::Add(TreeNode* node, TreeNode* parent)
{
    if (node == NULL) {
        return false;
    }
    if (parent != NULL) {
        node->parent = parent;
        if (parent->child == NULL) {
            parent->child = node;
        } else {
            TreeNode* last = parent->child;
            while (last->next != NULL) {
                last = last->next;
            }
            last->next = node;
            node->prev = last;
        }
    } else if (m_pRoot == NULL) {
        m_pRoot = node;
    } else {
        TreeNode* last = m_pRoot;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = node;
        node->prev = last;
    }
    return true;
}

// 0x0052221C (name is ours)
bool oml::framework::ProcessManager::Tree::Remove(TreeNode* node)
{
    if (node == NULL || node->child != NULL) {
        return false;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else if (node->parent != NULL) {
        node->parent->child = node->next;
    } else if (m_pRoot == node) {
        m_pRoot = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
    node->parent = NULL;
    return true;
}

// 0x00522298 (name is ours)
oml::framework::ProcessManager::Tree::Tree() : m_pRoot(NULL)
{
}

ProcessManager::TreeNode* oml::framework::ProcessManager::Tree::GetRoot() const
{
    return m_pRoot;
}

// 0x0074880C (name is ours; a copy, inline in the original)
s32 oml::framework::ProcessManager::Tree::Count(ProcessIndex index) const
{
    s32 count = 0;
    for (TreeNode* node = m_pRoot; node != NULL; node = node->GetNextPreorder()) {
        if (node->GetProcess()->GetIndex() == index) {
            count++;
        }
    }
    return count;
}

// 0x0074885C (name is ours; a copy, inline in the original)
ProcessManager::TreeNode* oml::framework::ProcessManager::Tree::Find(ProcessIndex index, const TreeNode* start) const
{
    TreeNode* node = (start == NULL) ? m_pRoot : start->GetNextPreorder();
    for (; node != NULL; node = node->GetNextPreorder()) {
        if (node->GetProcess()->GetIndex() == index) {
            return node;
        }
    }
    return NULL;
}
} // namespace framework
} // namespace oml
