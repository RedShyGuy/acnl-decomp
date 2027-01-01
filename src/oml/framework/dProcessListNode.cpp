#include "oml/framework/dProcessManager.h"

namespace oml {
namespace framework {
// 0x005222A4 (name is ours)
void oml::framework::ProcessManager::ListNode::SetPriority(u16 newValue)
{
    priority = newValue;
    newPriority = newValue;
}

// 0x005222B0 (name is ours)
void oml::framework::ProcessManager::ListNode::ApplyPriority()
{
    priority = newPriority;
}

// 0x005222BC (name is ours)
oml::framework::ProcessManager::ListNode::ListNode() : prev(NULL), next(NULL), process(NULL), priority(0), newPriority(0)
{
}

// 0x007488BC (name is ours)
bool oml::framework::ProcessManager::ListNode::IsPriorityChanged() const
{
    return newPriority != priority;
}

ProcessManager::ListNode* oml::framework::ProcessManager::ListNode::GetNext() const
{
    return next;
}

u16 oml::framework::ProcessManager::ListNode::GetPriority() const
{
    return priority;
}

Process* oml::framework::ProcessManager::ListNode::GetProcess() const
{
    return process;
}

void oml::framework::ProcessManager::ListNode::SetProcess(Process* newProcess)
{
    process = newProcess;
}
} // namespace framework
} // namespace oml
