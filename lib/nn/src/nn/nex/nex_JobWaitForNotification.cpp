#include "nn/nex/nex_JobWaitForNotification.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_Credentials.h"
#include "nn/nex/nex_CriticalSection.h"
#include "nn/nex/nex_GlobalNotificationEventManager.h"
#include "nn/nex/nex_MyNotificationEventHandler.h"
#include "nn/nex/nex_NotificationEventManager.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x0039CF1C slot 0x34 (name is ours)
nn::nex::qResult nn::nex::JobWaitForNotification::Initialize(unsigned int callContextId, unsigned int type, unsigned int subType, unsigned int timeout, unsigned int param1,
                                                             nn::nex::NotificationEventFilterInterface** ppFilter, nn::nex::NotificationEvent* pEvent)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    m_CallContextId = callContextId;
    m_Timeout = timeout;
    ProtocolCallContext* pContext = static_cast<ProtocolCallContext*>(Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId));
    Credentials* pCredentials = pContext->m_pCredentials;
    m_pManager = new NotificationEventManager(NULL);
    m_pManager->m_Unknown0x80 = true;
    m_pManager->m_ProtocolId = RVClientCore::NOTIFICATION_PROTOCOL_ID;
    m_pManager->SetFlag(Protocol::FLAG_UNKNOWN_8);
    m_pManager->m_PrincipalId = pCredentials->m_PrincipalId;
    m_pManager->m_ConnectionId = pCredentials->m_ConnectionId;
    m_pHandler = new MyNotificationEventHandler(type, subType, &m_Event);
    m_pManager->RegisterEventHandler(m_pHandler);
    RVClientCore::GetInstance()->m_pNotificationManager->RegisterGlobalNotificationEventManager(m_pManager);
    m_IsRegistered = true;
    m_Chrono.Start();
    if (ppFilter != NULL) {
        *ppFilter = m_pHandler;
    } else {
        m_pHandler->FilterByParam1(param1);
    }
    m_pOutEvent = pEvent;
    SetStep(Step(&JobWaitForNotification::WaitForEvent, ""));
    return qResult(true);
}

// 0x0039D0FC (name is ours)
void nn::nex::JobWaitForNotification::CompleteJob(const nn::nex::qResult& result)
{
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        if (result) {
            if (m_pOutEvent != NULL) {
                *m_pOutEvent = *m_pHandler->m_pResult;
            }
            pContext->SignalSuccess(result);
        } else {
            pContext->SignalFailure(result);
        }
    }
    SetToComplete();
}

// 0x0039D190 (name is ours)
void nn::nex::JobWaitForNotification::WaitForEvent()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    if (m_pHandler->m_IsFound) {
        CompleteJob(qResult(qResult::SUCCESS));
        return;
    }
    if (static_cast<s32>(m_Chrono.Check()) > static_cast<s32>(m_Timeout)) {
        CompleteJob(qResult(RESULT_TIMEOUT));
        return;
    }
    SetToWaiting(WAIT_TIME);
}

// 0x0039D270 (name is ours)
bool nn::nex::JobWaitForNotification::WaitForNotification(nn::nex::CallContext* pContext, unsigned int type, unsigned int subType, unsigned int timeout,
                                                          nn::nex::NotificationEventFilterInterface** ppFilter, nn::nex::NotificationEvent* pEvent)
{
    return WaitForNotification(pContext, type, subType, timeout, 0, ppFilter, pEvent);
}

// 0x0039D29C (name is ours)
bool nn::nex::JobWaitForNotification::WaitForNotification(nn::nex::CallContext* pContext, unsigned int type, unsigned int subType, unsigned int timeout, unsigned int param1,
                                                          nn::nex::NotificationEventFilterInterface** ppFilter, nn::nex::NotificationEvent* pEvent)
{
    if (pContext->InitiateCall()) {
        JobWaitForNotification* pJob = new JobWaitForNotification();
        qResult result = pJob->Initialize(pContext->m_Id, type, subType, timeout, param1, ppFilter, pEvent);
        if (result) {
            Scheduler::GetInstance()->Queue(pJob, false);
            return qResult(qResult::SUCCESS);
        }
        pJob->ReleaseRef();
    }
    return qResult(RESULT_CALL_FAILED);
}

// 0x0039D4FC slot 0x00
// 0x0039D44C (deleting dtor)
nn::nex::JobWaitForNotification::~JobWaitForNotification()
{
    if (m_IsRegistered) {
        RVClientCore::GetInstance()->m_pNotificationManager->UnregisterGlobalNotificationEventManager(m_pManager);
        m_pManager->UnregisterEventHandler(m_pHandler);
        if (m_pHandler != NULL) {
            delete m_pHandler;
        }
        m_pHandler = NULL;
        if (m_pManager != NULL) {
            delete m_pManager;
        }
        m_pManager = NULL;
    }
}

} // namespace nex
} // namespace nn
