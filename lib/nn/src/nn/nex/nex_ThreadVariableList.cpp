#include "nn/nex/nex_ThreadVariableList.h"

namespace nn {
namespace nex {
// 0x0096C915 (name is ours)
bool ThreadVariableRoot::s_IsListCreated = false;
// 0x0096CA3C (name is ours)
ThreadVariableList* ThreadVariableList::s_pInstance = NULL;
// 0x0096CA40 (name is ours)
u32 ThreadVariableList::s_Unknown0x96CA40 = 0;
// 0x0096CA44 (name is ours)
u32 ThreadVariableList::s_Unknown0x96CA44 = 0;

// (the original has more statics that only functions use that the linker removed; name is ours)
void nn::nex::ThreadVariableList::ResetUnknownStatics()
{
    s_Unknown0x96CA40 = 0;
    s_Unknown0x96CA44 = 0;
}

// 0x00390468 (name is ours)
__attribute__((noinline)) void nn::nex::ThreadVariableList::ClearThread(u32 threadId)
{
    if (!ThreadVariableRoot::s_IsListCreated) {
        return;
    }
    ScopedCS lock(m_Lock);
    for (qChain<ThreadVariableRoot*, DefaultChainPolicy<ThreadVariableRoot*> >::iterator it = m_Variables.begin(); it != m_Variables.end(); ++it) {
        (*it)->ClearThread(threadId);
    }
}

// 0x003904E8 (name is ours)
void nn::nex::ThreadVariableList::Remove(ThreadVariableRoot* pVariable)
{
    if (!ThreadVariableRoot::s_IsListCreated) {
        return;
    }
    ScopedCS lock(m_Lock);
    m_Variables.remove(pVariable);
}

// 0x003905E4
// 0x003905B4 (deleting dtor)
__attribute__((noinline)) nn::nex::ThreadVariableList::~ThreadVariableList()
{
    if (ThreadVariableRoot::s_IsListCreated) {
        ScopedCS lock(m_Lock);
        for (qChain<ThreadVariableRoot*, DefaultChainPolicy<ThreadVariableRoot*> >::iterator it = m_Variables.begin(); it != m_Variables.end(); ++it) {
            (*it)->ClearAll();
        }
    }
    ThreadVariableRoot::s_IsListCreated = false;
}

// 0x007E4470
// 0x007E4440 (deleting dtor)
template qChain<ThreadVariableRoot*, DefaultChainPolicy<ThreadVariableRoot*> >::~qChain();

} // namespace nex
} // namespace nn
