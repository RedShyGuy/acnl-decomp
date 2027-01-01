#include "oml/framework/dProcessManager.h"

namespace oml {
namespace framework {
// 0x005222D8 (name is ours)
oml::framework::ProcessManager::TreeNode::TreeNode() : process(NULL), parent(NULL), child(NULL), prev(NULL), next(NULL)
{
}

ProcessManager::TreeNode* oml::framework::ProcessManager::TreeNode::GetParent() const
{
    return parent;
}

ProcessManager::TreeNode* oml::framework::ProcessManager::TreeNode::GetChild() const
{
    return child;
}

ProcessManager::TreeNode* oml::framework::ProcessManager::TreeNode::GetNext() const
{
    return next;
}

// 0x007488D4 (name is ours)
Process* oml::framework::ProcessManager::TreeNode::GetProcess() const
{
    return process;
}

void oml::framework::ProcessManager::TreeNode::SetProcess(Process* newProcess)
{
    process = newProcess;
}

// 0x007488DC (name is ours)
ProcessManager::TreeNode* oml::framework::ProcessManager::TreeNode::GetNextPreorder() const
{
    if (child != NULL) {
        return child;
    }
    return GetNextSkipChildren();
}

// 0x00748928 (name is ours)
ProcessManager::TreeNode* oml::framework::ProcessManager::TreeNode::GetNextSkipChildren() const
{
    if (next != NULL) {
        return next;
    }
    for (TreeNode* node = parent; node != NULL; node = node->parent) {
        if (node->next != NULL) {
            return node->next;
        }
    }
    return NULL;
}
} // namespace framework
} // namespace oml
