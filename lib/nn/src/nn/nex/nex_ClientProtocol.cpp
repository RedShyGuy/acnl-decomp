#include "nn/nex/nex_ClientProtocol.h"
#include "nn/nex/nex_ServerProtocol.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_Credentials.h"
#include "nn/nex/nex_EndPoint.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRequestBrokerInterface.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_ResultCodes.h"
#include <wchar.h>

namespace nn {
namespace nex {
// 0x00370834 (name is ours)
bool nn::nex::ClientProtocol::SendRequest(nn::nex::ProtocolCallContext* pContext, nn::nex::Message* pMessage)
{
    if (pContext == NULL) {
        return false;
    }
    if (m_IsEndPointKept) {
        return SendOverLocalLoopback(pContext, pMessage);
    }
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    EndPoint* pEndPoint;
    if (pContext->m_pCredentials != NULL) {
        pEndPoint = pContext->m_pCredentials->GetConnection(m_ProtocolId);
    } else if (m_pConnection != NULL) {
        pEndPoint = m_pConnection;
    } else if (m_pDefaultCredentials != NULL) {
        pEndPoint = m_pDefaultCredentials->GetConnection(m_ProtocolId);
    } else {
        pEndPoint = NULL;
    }
    if (pEndPoint == NULL) {
        pContext->SetStateImpl(CallContext::STATE_FAILURE, qResult(RESULT_FAILURE), false);
        return false;
    }
    qResult result;
    {
        ScopedCS sendLock(Scheduler::GetInstance()->m_Lock);
        result = pEndPoint->_Send(pMessage->GetBuffer(), 1, false, 0, 0);
    }
    bool isSuccess = false;
    if (result.Equals(isSuccess)) {
        pContext->SignalFailure(result);
        return false;
    }
    pContext->SetOwner(pEndPoint, pEndPoint->m_ConnectionId);
    return true;
}

// 0x00370A18 | fefates:bytes [tier B]
void nn::nex::ClientProtocol::ProcessResponse(nn::nex::Message* pMessage, nn::nex::EndPoint* pEndPoint)
{
    if (!m_IsEndPointKept || pEndPoint != NULL) {
        m_pEndPoint = pEndPoint;
        m_IsEndPointKept = false;
        if (pEndPoint == NULL) {
            m_PrincipalId = 0;
            m_ConnectionId = 0;
        } else {
            m_PrincipalId = pEndPoint->m_PrincipalId;
            m_ConnectionId = pEndPoint->m_ConnectionId;
        }
    }
    if (pEndPoint != NULL
        && (pEndPoint->m_PrincipalId - SPECIAL_PRINCIPAL_FIRST < SPECIAL_PRINCIPAL_COUNT
            || (pEndPoint->GetSupportedFunctionsFlags() & FUNCTION_UNKNOWN_08000000) == 0)) {
        pMessage->m_IsWithoutStructureHeader = true;
    }
    qResult result;
    ExtractCallOutcome(pMessage, &result);
    ProtocolCallContext* pContext = static_cast<ProtocolCallContext*>(RetrieveCallContext(pMessage));
    if (pContext == NULL) {
        return;
    }
    if (pMessage->m_IsError) {
        pContext->SignalFailure(qResult(RESULT_BUFFER_TOO_SMALL));
        return;
    }
    if (!result) {
        pContext->SignalFailure(result);
        return;
    }
    ExtractCallSpecificResults(pMessage, pContext);
    if (pMessage->m_IsError) {
        pContext->SignalFailure(qResult(RESULT_BUFFER_TOO_SMALL));
        return;
    }
    pContext->SetStateImpl(CallContext::STATE_SUCCESS, qResult(RESULT_SUCCESS), true);
}

// 0x00370C88 | fefates:bytes [tier B]
bool nn::nex::ClientProtocol::SendOverLocalLoopback(nn::nex::ProtocolCallContext* pContext, nn::nex::Message* pMessage)
{
    Protocol* pServer = m_pBroker->FindProtocol(m_ProtocolId);
    if (pServer == NULL) {
        pContext->SignalFailure(qResult(RESULT_NOT_IMPLEMENTED));
        return false;
    }
    Message request(pMessage->GetBuffer());
    u8 key;
    request.ExtractPrimitive(&key);
    if ((key & SHORT_PROTOCOL_ID) == SHORT_PROTOCOL_ID) {
        u16 protocolId;
        request.ExtractPrimitive(&protocolId);
    }
    qResult result = pServer->m_pBroker->ProcessLocalCall(&request, this, pServer, 0);
    if (result) {
        return true;
    }
    if (pContext->m_State == CallContext::STATE_CALL_IN_PROGRESS) {
        pContext->SignalFailure(result);
    }
    return false;
}

// 0x00370DD4 | fefates:bytes [tier B]
void nn::nex::ClientProtocol::SetDefaultCredentials(nn::nex::Credentials* pCredentials)
{
    if (m_pDefaultCredentials != NULL) {
        m_pDefaultCredentials->ReleaseRef();
        m_pDefaultCredentials = NULL;
    }
    if (pCredentials != NULL) {
        m_pDefaultCredentials = pCredentials;
        pCredentials->AcquireRef();
    }
}

// 0x00370E60
void nn::nex::ClientProtocol::vf_0x10()
{
    // nothing to do in this build
}

// 0x00370E64 | fefates:bytes [tier B]
nn::nex::ClientProtocol::ClientProtocol(unsigned int flags) : Protocol(flags), m_pDefaultCredentials(NULL)
{
}

// 0x00370EF0 | fefates:bytes [tier B]
// 0x00370EDC (deleting dtor)
nn::nex::ClientProtocol::~ClientProtocol()
{
    if (m_pDefaultCredentials != NULL) {
        m_pDefaultCredentials->ReleaseRef();
        m_pDefaultCredentials = NULL;
    }
}

// 0x003D5828 | fefates:callgraph [tier C]
void nn::nex::ClientProtocol::SetCallError(nn::nex::qResult result)
{
    // (the trace of the error is not in this build)
}

} // namespace nex
} // namespace nn
