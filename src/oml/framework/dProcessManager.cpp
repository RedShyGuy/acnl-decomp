#include "oml/framework/dProcessManager.h"

namespace oml {
namespace framework {
// 0x009762AC
ProcessManager* ProcessManager::s_pInstance = NULL;
// 0x009762B0
s32 ProcessManager::s_HandleCounter = 0;

// 0x005202C0 | libgarden [tier A]
Process* oml::framework::ProcessManager::CreateProcess(ProcessIndex index, u32 arg, u8 type)
{
    return Create(GetInfo(index), NULL, arg, type);
}

// 0x005202F4 (name after libgarden)
Process* oml::framework::ProcessManager::CreateProcess(ProcessIndex index, Process* parent, u32 arg, u8 type)
{
    if (parent == NULL || parent->IsStopped() || parent->GetState() == Process::STATE_STOPPING) {
        return NULL;
    }
    return Create(GetInfo(index), GetTreeNode(parent), arg, type);
}

// 0x005203A8 (name is ours)
void oml::framework::ProcessManager::Activate(ListNode* node)
{
    m_InitializeList.Remove(GetCalcNode(node->GetProcess()));
    if (m_Step != STEP_CALC) {
        m_CalcList.InsertSorted(GetCalcNode(node->GetProcess()));
        m_DrawList.InsertSorted(GetDrawNode(node->GetProcess()));
        node->GetProcess()->SetState(Process::STATE_RUNNING);
    } else {
        node->GetProcess()->SetActivationPending(true);
    }
}

// 0x005204DC | libgarden [tier A]
ProcessManager* oml::framework::ProcessManager::Get()
{
    return s_pInstance;
}

// 0x005204EC (name is ours)
void oml::framework::ProcessManager::Draw()
{
    if (!(m_DisabledSteps & DISABLE_DRAW)) {
        m_Step = STEP_DRAW;
        for (ListNode* node = m_DrawList.GetHead(); node != NULL;) {
            ListNode* next = node->GetNext();
            if (!node->GetProcess()->IsStopped() && !IsHidden(node->GetProcess()->GetHandle())) {
                node->GetProcess()->RunDraw();
            }
            node = next;
        }
    }
    m_Step = STEP_NONE;
}

void oml::framework::ProcessManager::AddNodes(Process* process, TreeNode* parent)
{
    TreeNode* treeNode = GetTreeNode(process);
    ListNode* processNode = GetProcessNode(process);
    m_Tree.Add(treeNode, parent);
    m_ProcessList.PushFront(processNode);
}

// 0x005205D4 (name is ours)
Process* oml::framework::ProcessManager::Create(const ProcessInfo* info, TreeNode* parent, u32 arg, u8 type)
{
    if (info == NULL) {
        return NULL;
    }
    const ProcessIndex index = info->index;
    if (m_Step == STEP_DRAW) {
        return NULL;
    }
    Process* process = CallCreate(index);
    if (process == NULL) {
        return NULL;
    }
    process->Set(index, arg, type);
    GetTreeNode(process)->SetProcess(process);
    GetCalcNode(process)->SetProcess(process);
    GetDrawNode(process)->SetProcess(process);
    GetProcessNode(process)->SetProcess(process);
    m_CalcNodes[GetSlot(process->GetHandle())].SetPriority(info->calcPriority);
    m_DrawNodes[GetSlot(process->GetHandle())].SetPriority(info->drawPriority);
    m_Flags[GetSlot(process->GetHandle())] = 0;
    const Result result = process->RunInitialize();
    if (result == RESULT_SUCCESS) {
        Activate(GetCalcNode(process));
    } else if (result == RESULT_FAIL) {
        process->Stop();
    }
    if (!process->IsStopped() && !process->IsActivationPending() && process->GetState() == Process::STATE_CREATED) {
        if (m_Step == STEP_INITIALIZE) {
            process->SetInitializationDeferred(true);
        } else {
            m_InitializeList.PushBack(GetCalcNode(process));
        }
    }
    AddNodes(process, parent);
    if (parent != NULL) {
        const s32 parentHandle = parent->GetProcess()->GetHandle();
        if (IsPausingChildren(parentHandle) || IsPaused(parentHandle)) {
            m_Flags[GetSlot(process->GetHandle())] |= FLAG_PAUSED;
        }
        if (IsHidingChildren(parentHandle) || IsHidden(parentHandle)) {
            m_Flags[GetSlot(process->GetHandle())] |= FLAG_HIDDEN;
        }
    }
    return process;
}

// 0x00520B74 (name is ours)
void oml::framework::ProcessManager::Stop(Process* process)
{
    if (process->IsStopped() || process->GetState() == Process::STATE_STOPPING) {
        return;
    }
    process->SetStopped(true);
    process->OnNotify();
    for (TreeNode* child = GetTreeNode(process)->GetChild(); child != NULL; child = child->GetNext()) {
        Stop(child->GetProcess());
    }
}

// 0x00520C30 (name is ours)
void oml::framework::ProcessManager::ShowChildren(s32 handle)
{
    m_Flags[GetSlot(handle)] &= ~FLAG_HIDE_CHILDREN;
}

// 0x00520C64 (name is ours)
void oml::framework::ProcessManager::HideChildren(s32 handle)
{
    m_Flags[GetSlot(handle)] |= FLAG_HIDE_CHILDREN;
}

// 0x00520C98 (name is ours)
bool oml::framework::ProcessManager::AreStepsDisabled(u8 steps) const
{
    return (steps & ~m_DisabledSteps) == 0;
}

// 0x00520CB4 (name is ours)
bool oml::framework::ProcessManager::InitializeAll()
{
    for (ListNode* node = m_InitializeList.GetHead(); node != NULL;) {
        ListNode* next = node->GetNext();
        const Result result = node->GetProcess()->RunInitialize();
        if (result == RESULT_SUCCESS) {
            Activate(node);
        } else if (result == RESULT_FAIL) {
            node->GetProcess()->Stop();
        }
        node = next;
    }
    return true;
}

void oml::framework::ProcessManager::DestroyProcess(ListNode* node)
{
    if (node == NULL) {
        return;
    }
    Process* process = node->GetProcess();
    if (process == NULL) {
        return;
    }
    TreeNode* treeNode = GetTreeNode(process);
    ListNode* processNode = GetProcessNode(process);
    m_Tree.Remove(treeNode);
    m_ProcessList.Remove(processNode);
    m_FinalizeList.Remove(GetCalcNode(process));
    const u32 slot = GetSlot(process->GetHandle());
    m_CalcNodes[slot].SetProcess(NULL);
    m_DrawNodes[slot].SetProcess(NULL);
    m_ProcessNodes[slot].SetProcess(NULL);
    m_TreeNodes[slot].SetProcess(NULL);
    CallDestroy(process->GetIndex(), process);
}

// 0x00520E88 (name is ours)
bool oml::framework::ProcessManager::FinalizeAll()
{
    for (ListNode* node = m_FinalizeList.GetHead(); node != NULL;) {
        ListNode* next = node->GetNext();
        TreeNode* child = GetTreeNode(node->GetProcess())->GetChild();
        if ((child == NULL || child->GetProcess() == NULL) && node->GetProcess()->RunFinalize() == RESULT_SUCCESS) {
            DestroyProcess(node);
        }
        node = next;
    }
    return true;
}

// 0x005210C4 (name is ours)
void oml::framework::ProcessManager::ResumeChildren(s32 handle)
{
    m_Flags[GetSlot(handle)] &= ~FLAG_PAUSE_CHILDREN;
}

// 0x005210F8 (name is ours)
void oml::framework::ProcessManager::PauseChildren(s32 handle)
{
    m_Flags[GetSlot(handle)] |= FLAG_PAUSE_CHILDREN;
}

// 0x0052112C (name is ours)
void oml::framework::ProcessManager::Update()
{
    if (!(m_DisabledSteps & DISABLE_UPDATE)) {
        m_Step = STEP_UPDATE;
        for (TreeNode* node = m_Tree.GetRoot(); node != NULL;) {
            TreeNode* next = node->GetNextPreorder();
            UpdateProcess(node);
            node = next;
        }
    }
    if (!(m_DisabledSteps & DISABLE_FINALIZE)) {
        m_Step = STEP_FINALIZE;
        FinalizeAll();
    }
    if (!(m_DisabledSteps & DISABLE_INITIALIZE)) {
        m_Step = STEP_INITIALIZE;
        InitializeAll();
    }
    if (!(m_DisabledSteps & DISABLE_CALC)) {
        m_Step = STEP_CALC;
        for (ListNode* node = m_CalcList.GetHead(); node != NULL;) {
            ListNode* next = node->GetNext();
            if (!node->GetProcess()->IsStopped() && !IsPaused(node->GetProcess()->GetHandle())) {
                node->GetProcess()->RunCalc();
            }
            node = next;
        }
    }
    m_Step = STEP_NONE;
}

// 0x00521298 (name is ours)
oml::framework::ProcessManager::ProcessManager() : m_Step(STEP_UPDATE), m_DisabledSteps(0)
{
    for (s32 i = 0; i < PROCESS_MAX; i++) {
        m_Flags[GetSlot(i)] = 0;
    }
    s_pInstance = this;
}

// 0x0052177C (name is ours)
void oml::framework::ProcessManager::UpdateProcess(TreeNode* node)
{
    if (node->GetProcess()->IsStopped()) {
        node->GetProcess()->SetStopped(false);
        if (node->GetProcess()->GetState() == Process::STATE_RUNNING) {
            m_CalcList.Remove(GetCalcNode(node->GetProcess()));
            m_DrawList.Remove(GetDrawNode(node->GetProcess()));
        } else {
            m_InitializeList.Remove(GetCalcNode(node->GetProcess()));
        }
        ListNode* calcNode = GetCalcNode(node->GetProcess());
        if (calcNode != NULL) {
            m_FinalizeList.PushFront(calcNode);
        }
        node->GetProcess()->SetState(Process::STATE_STOPPING);
        for (TreeNode* child = GetTreeNode(node->GetProcess())->GetChild(); child != NULL; child = child->GetNext()) {
            child->GetProcess()->Stop();
        }
        return;
    }
    TreeNode* parentNode = GetTreeNode(node->GetProcess())->GetParent();
    Process* parent = (parentNode != NULL) ? parentNode->GetProcess() : NULL;
    const s32 handle = node->GetProcess()->GetHandle();
    if (parent != NULL) {
        const s32 parentHandle = parent->GetHandle();
        if (IsPausingChildren(parentHandle) || IsPaused(parentHandle)) {
            m_Flags[GetSlot(handle)] |= FLAG_PAUSED;
        } else if (IsPaused(handle)) {
            m_Flags[GetSlot(handle)] &= ~FLAG_PAUSED;
        }
        if (IsHidingChildren(parentHandle) || IsHidden(parentHandle)) {
            m_Flags[GetSlot(handle)] |= FLAG_HIDDEN;
        } else if (IsHidden(handle)) {
            m_Flags[GetSlot(handle)] &= ~FLAG_HIDDEN;
        }
    }
    if (node->GetProcess()->GetState() == Process::STATE_RUNNING) {
        if (GetCalcNode(node->GetProcess())->IsPriorityChanged()) {
            m_CalcList.Remove(GetCalcNode(node->GetProcess()));
            GetCalcNode(node->GetProcess())->ApplyPriority();
            m_CalcList.InsertSorted(GetCalcNode(node->GetProcess()));
        }
        if (GetDrawNode(node->GetProcess())->IsPriorityChanged()) {
            m_DrawList.Remove(GetDrawNode(node->GetProcess()));
            GetDrawNode(node->GetProcess())->ApplyPriority();
            m_DrawList.InsertSorted(GetDrawNode(node->GetProcess()));
        }
        return;
    }
    if (node->GetProcess()->GetState() == Process::STATE_STOPPING) {
        return;
    }
    if (node->GetProcess()->IsInitializationDeferred()) {
        node->GetProcess()->SetInitializationDeferred(false);
        m_InitializeList.PushBack(GetCalcNode(node->GetProcess()));
        return;
    }
    if (node->GetProcess()->IsActivationPending()) {
        node->GetProcess()->SetActivationPending(false);
        m_CalcList.InsertSorted(GetCalcNode(node->GetProcess()));
        m_DrawList.InsertSorted(GetDrawNode(node->GetProcess()));
        node->GetProcess()->SetState(Process::STATE_RUNNING);
    }
}

// 0x007485A4 (name is ours; a copy for the game, inline in the original)
Process* oml::framework::ProcessManager::GetFirstChild(const Process* process) const
{
    TreeNode* child = GetTreeNode(process)->GetChild();
    if (child == NULL) {
        return NULL;
    }
    return child->GetProcess();
}

// 0x007485FC (name is ours; a copy, inline in the original)
s32 oml::framework::ProcessManager::AllocHandle()
{
    do {
        s_HandleCounter++;
    } while (m_TreeNodes[GetSlot(s_HandleCounter)].GetProcess() != NULL);
    if (s_HandleCounter == -1) {
        // (all handles used: the original stops here)
        for (;;) {
        }
    }
    return s_HandleCounter;
}

// 0x0074866C (name is ours; a copy for the game, inline in the original)
bool oml::framework::ProcessManager::HasUninitializedDescendant(const Process* process) const
{
    TreeNode* end = GetTreeNode(process)->GetNextSkipChildren();
    for (TreeNode* node = GetTreeNode(process)->GetChild(); node != NULL && node != end; node = node->GetNextPreorder()) {
        Process* descendant = node->GetProcess();
        if (descendant->GetState() == Process::STATE_CREATED) {
            return descendant != NULL;
        }
    }
    return false;
}

// 0x00748748 (name is ours; a copy for the game, inline in the original)
u8 oml::framework::ProcessManager::IsPausingChildren(s32 handle) const
{
    return m_Flags[GetSlot(handle)] & FLAG_PAUSE_CHILDREN;
}

// 0x00748774 (name is ours; a copy for the game, inline in the original)
Process* oml::framework::ProcessManager::FindProcess(ProcessIndex index, const Process* parent) const
{
    TreeNode* node = m_Tree.Find(index, parent != NULL ? GetTreeNode(parent) : NULL);
    if (node == NULL) {
        return NULL;
    }
    return node->GetProcess();
}
} // namespace framework
} // namespace oml
