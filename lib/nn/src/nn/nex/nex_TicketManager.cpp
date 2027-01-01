#include "nn/nex/nex_TicketManager.h"
#include "nn/nex/nex_AuthenticationClient.h"
#include "nn/nex/nex_CallContext.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_JobTicketManagerAcquireTicket.h"
#include "nn/nex/nex_JobTicketManagerLoginWithData.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_Ticket.h"

namespace nn {
namespace nex {
// 0x0036EC1C | mk7dlp:bytes [tier A]
void nn::nex::TicketManager::InsertTicket(unsigned principalId, nn::nex::Ticket* pTicket)
{
    m_Tickets[principalId] = pTicket;
}

// 0x0036ED64 | fefates:callgraph [tier C]
bool nn::nex::TicketManager::AcquireTicket(nn::nex::CallContext* pContext, unsigned int sourceId, unsigned int targetId, nn::nex::Ticket** ppTicket)
{
    ScopedCS lock(Core::GetScheduler()->m_Lock);
    if (!pContext->InitiateCall()) {
        return false;
    }
    pContext->m_Deadline = m_pClient->m_CallDeadline;
    Core::GetScheduler()->Queue(new JobTicketManagerAcquireTicket(pContext->m_Id, this, sourceId, targetId, ppTicket),
                                false);
    return true;
}

// 0x0036EEE4
bool nn::nex::TicketManager::LoginWithData(nn::nex::CallContext* pContext, nn::nex::qResult* pResult, const char* pPassword, unsigned int* pPrincipalId,
                                           nn::nex::RVConnectionData* pConnectionData, const nn::nex::AnyObjectHolder<nn::nex::Data, nn::nex::String>* pData)
{
    ScopedCS lock(Core::GetScheduler()->m_Lock);
    if (!pContext->InitiateCall()) {
        return false;
    }
    Core::GetScheduler()->Queue(new JobTicketManagerLoginWithData(pContext->m_Id, this, pResult, pPassword,
                                                                  pPrincipalId, pConnectionData, pData), false);
    return true;
}

// 0x0036F098 | fefates:bytes [tier B]
void nn::nex::TicketManager::ReleaseTicket(nn::nex::Ticket* pTicket)
{
    pTicket->ReleaseRef();
    if (pTicket->m_RefCount != 1) {
        return;
    }
    // only the manager holds it
    m_Tickets.erase(pTicket->m_Unknown0x30);
    pTicket->ReleaseRef();
}

// 0x0036F244 | mk7dlp:bytes [tier A]
nn::nex::TicketManager::TicketManager(nn::nex::AuthenticationClient* pClient) : m_pClient(pClient)
{
    // nothing to do
}

} // namespace nex
} // namespace nn

