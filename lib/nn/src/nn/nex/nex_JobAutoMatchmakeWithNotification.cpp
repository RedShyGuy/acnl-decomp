#include "nn/nex/nex_JobAutoMatchmakeWithNotification.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_JobWaitForNotification.h"
#include "nn/nex/nex_MatchmakeExtensionClient.h"
#include "nn/nex/nex_NotificationEventFilterInterface.h"
#include "nn/nex/nex_ResultCodes.h"

#include <stdlib.h>

namespace nn {
namespace nex {
namespace {
// the notification of the gathering and the outcomes that it gives (m_uiParam3)
const u32 NOTIFICATION_TYPE = 125;
const u32 NOTIFICATION_GATHERING = 1;
const u32 NOTIFICATION_UNAVAILABLE = 3;
const u32 NOTIFICATION_TIMEOUT = 4;
const u32 NOTIFICATION_FULL = 5;
const u32 NOTIFICATION_TIMEOUT_MS = 0x7FFFFFFF;

// (inline) the automatic matchmaking of the client's protocol (the name is ours)
inline bool CallAutoMatchmakeWithParam(MatchmakeExtensionClient* pClient, ProtocolCallContext* pContext, const AutoMatchmakeParam& param, u64* pGatheringId)
{
    return pClient->m_Extension.CallMethod45(pContext, param, pGatheringId);
}
} // namespace

// 0x00380920 (name is ours)
void nn::nex::JobAutoMatchmakeWithNotification::CompleteJob(const nn::nex::qResult& result)
{
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        if (result) {
            *m_pSession = m_Session;
            pContext->SignalSuccess(result);
        } else {
            pContext->SignalFailure(result);
        }
    } else {
        m_ProtocolCallContext.Cancel(CallContext::STATE_CANCELLED);
        m_NotificationContext.Cancel(CallContext::STATE_CANCELLED);
    }
    SetToComplete();
}

// 0x003809C4 (name is ours)
void nn::nex::JobAutoMatchmakeWithNotification::ProcessNotification()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    if (m_NotificationContext.m_State != CallContext::STATE_SUCCESS) {
        CompleteJob(qResult(m_NotificationContext.m_Result));
        return;
    }
    switch (m_Event.m_uiParam3) {
    case NOTIFICATION_GATHERING: {
        // the gathering id is the text of the notification
        char* pEnd = NULL;
        char* pText;
        m_Event.m_strParam.CreateCopy(&pText);
        m_NotifiedGatheringId = std::strtoul(pText, &pEnd, 10);
        String::ReleaseCopy(pText);
        if (m_NotifiedGatheringId != 0) {
            SetStep(Step(&JobAutoMatchmakeWithNotification::CallGetMatchmakeSession, ""));
            return;
        }
        CompleteJob(qResult(RESULT_FAILURE));
        return;
    }
    case NOTIFICATION_UNAVAILABLE:
        CompleteJob(qResult(RESULT_GATHERING_UNAVAILABLE));
        return;
    case NOTIFICATION_TIMEOUT:
        CompleteJob(qResult(RESULT_INVALID_ARGUMENT));
        return;
    case NOTIFICATION_FULL:
        CompleteJob(qResult(RESULT_GATHERING_FULL));
        return;
    default:
        CompleteJob(qResult(RESULT_FAILURE));
        return;
    }
}

// 0x00380BB8 (name is ours)
void nn::nex::JobAutoMatchmakeWithNotification::CallAutoMatchmake()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    m_ProtocolCallContext.Reset();
    // (locals: the order of the argument set-up of the original)
    ProtocolCallContext* pCallContext = &m_ProtocolCallContext;
    const AutoMatchmakeParam* pParam = &m_Param;
    if (!CallAutoMatchmakeWithParam(m_pClient, pCallContext, *pParam, &m_GatheringId)) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    Core::GetInstance()->GetCallContextRegister()->AssociateCallContext(m_CallContextId, m_ProtocolCallContext.m_Id);
    m_NotificationContext.Reset();
    if (!JobWaitForNotification::WaitForNotification(&m_NotificationContext, NOTIFICATION_TYPE, 0, NOTIFICATION_TIMEOUT_MS, &m_pFilter, &m_Event)) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    Core::GetInstance()->GetCallContextRegister()->AssociateCallContext(m_CallContextId, m_NotificationContext.m_Id);
    SetToSuspended();
    ResumeOnCallCompletion(&m_ProtocolCallContext, new Step(&JobAutoMatchmakeWithNotification::WaitForAutoMatchmake, ""));
}

// 0x00380D0C (name is ours)
void nn::nex::JobAutoMatchmakeWithNotification::WaitForAutoMatchmake()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    if (m_ProtocolCallContext.m_State != CallContext::STATE_SUCCESS) {
        CompleteJob(qResult(m_ProtocolCallContext.m_Result));
        return;
    }
    // the notification of the gathering
    m_pFilter->FilterByParam64(m_GatheringId);
    SetToSuspended();
    ContinueAfterCall(&m_NotificationContext, new Step(&JobAutoMatchmakeWithNotification::ProcessNotification, ""));
}

// 0x00380E08 (name is ours)
void nn::nex::JobAutoMatchmakeWithNotification::CallGetMatchmakeSession()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    m_ProtocolCallContext.Reset();
    u32 gatheringId = m_NotifiedGatheringId;
    if (!m_pClient->m_Extension.CallGetMatchmakeSession(&m_ProtocolCallContext, gatheringId, &m_Session)) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    Core::GetInstance()->GetCallContextRegister()->AssociateCallContext(m_CallContextId, m_ProtocolCallContext.m_Id);
    SetToSuspended();
    ResumeOnCallCompletion(&m_ProtocolCallContext, new Step(&JobAutoMatchmakeWithNotification::ProcessMatchmakeSession, ""));
}

// 0x00380F28 (name is ours)
void nn::nex::JobAutoMatchmakeWithNotification::ProcessMatchmakeSession()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    if (m_ProtocolCallContext.m_State != CallContext::STATE_SUCCESS) {
        CompleteJob(qResult(m_ProtocolCallContext.m_Result));
        return;
    }
    CompleteJob(qResult(RESULT_SUCCESS));
}

} // namespace nex
} // namespace nn
