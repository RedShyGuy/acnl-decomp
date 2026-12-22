#include "nn/nex/nex_SecurityContextManager.h"
#include "nn/nex/nex_Core.h"

namespace nn {
namespace nex {
// 0x0039DE20 (name is ours)
nn::nex::SecurityContextManager* nn::nex::SecurityContextManager::GetInstance()
{
    Core* pCore = Core::GetInstance();
    if (pCore == NULL) {
        return NULL;
    }
    return pCore->m_pSecurityContextManager;
}

// 0x0039DE34 | fefates:bytes [tier B]
u32 nn::nex::SecurityContextManager::StaticGetCurrentCID()
{
    Core* pCore = Core::GetInstance();
    const SecurityContextManager* pManager;
    if (pCore == NULL || (pManager = pCore->m_pSecurityContextManager) == NULL) {
        return 0;
    }
    if (pManager->m_Contexts.GetRef().size() == 0) {
        return 0;
    }
    return pManager->m_Contexts.GetRef().front().m_ConnectionId;
}

// 0x0039DE7C | fefates:bytes [tier B]
u32 nn::nex::SecurityContextManager::StaticGetCurrentPID()
{
    Core* pCore = Core::GetInstance();
    const SecurityContextManager* pManager;
    if (pCore == NULL || (pManager = pCore->m_pSecurityContextManager) == NULL) {
        return 0;
    }
    if (pManager->m_Contexts.GetRef().size() == 0) {
        return 0;
    }
    return pManager->m_Contexts.GetRef().front().m_PrincipalId;
}

// 0x0039DEC4 | mk7dlp:bytes [tier A]
void nn::nex::SecurityContextManager::Pop()
{
    qList<SecurityContext>& contexts = m_Contexts.GetRef();
    contexts.erase(contexts.begin());
}

// 0x0039DF20 | mk7dlp:callseq [tier A]
void nn::nex::SecurityContextManager::Push(unsigned int principalId, unsigned int connectionId, unsigned int address)
{
    m_Contexts.GetRef().push_front(SecurityContext(principalId, connectionId, address));
}

// 0x0039E014
nn::nex::SecurityContextManager::SecurityContextManager() : m_Contexts(qList<SecurityContext>())
{
}

// 0x0039E1E4
// 0x0039E1B0 (deleting dtor)
nn::nex::SecurityContextManager::~SecurityContextManager()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

// 0x0072D0B0 | fefates:bytes [tier B]
u32 nn::nex::SecurityContextManager::GetCurrentAddress() const
{
    if (m_Contexts.GetRef().size() == 0) {
        return 0;
    }
    return m_Contexts.GetRef().front().m_Address;
}

// 0x007D613C
// 0x007D610C (deleting dtor)
template nn::nex::ThreadVariable<nn::nex::qList<nn::nex::SecurityContext> >::~ThreadVariable();
} // namespace nex
} // namespace nn

