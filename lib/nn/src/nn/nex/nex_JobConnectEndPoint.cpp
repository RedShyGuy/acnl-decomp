#include "nn/nex/nex_JobConnectEndPoint.h"
#include "byteswap.h"
#include "nn/nex/nex_Buffer.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_ConnectionManager.h"
#include "nn/nex/nex_ConnectionOrientedStream.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_CriticalSection.h"
#include "nn/nex/nex_EndPoint.h"
#include "nn/nex/nex_InetAddress.h"
#include "nn/nex/nex_NATRelayInterface.h"
#include "nn/nex/nex_NATTraversalEngine.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_RootTransport.h"
#include "nn/nex/nex_Router.h"
#include "nn/nex/nex_RoutingStream.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_TransportAdapter.h"
#include "nn/nex/nex_UserContext.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// a URL with a relay always gets a NAT traversal (name is ours)
// 0x0096C931
bool JobConnectEndPoint::s_UsesNATTraversalForRelay = true;

namespace {
// the fault error of the end point that fails the job with RESULT_CONNECTION_REFUSED
const u32 FAULT_ERROR_REFUSED = 8;
// the trace flag of the job
const u64 TRACE_FLAG = 0x4000;

// (inline) the deadline of a timeout (0: none)
inline Time GetDeadline(s32 timeout)
{
    if (timeout == -1) {
        return Time();
    }
    return SystemClock::GetTime() + timeout;
}

} // namespace

// 0x0033F754 (name is ours)
void nn::nex::JobConnectEndPoint::OnConnectCompleted(nn::nex::EndPoint* pEndPoint, nn::nex::qResult result, const nn::nex::UserContext* pContext)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    JobConnectEndPoint* pJob = static_cast<JobConnectEndPoint*>(pContext->m_pPointer);
    if (pJob->m_State == STATE_SUSPENDED) {
        pJob->Trace(pJob->m_TraceFlags);
        pJob->m_Result = result;
        pJob->SetState(STATE_READY);
        pJob->ReleaseRef();
    }
}

// 0x0033F820 (name is ours)
void nn::nex::JobConnectEndPoint::OnDisconnectCompleted(nn::nex::EndPoint* pEndPoint, nn::nex::qResult result, const nn::nex::UserContext* pContext)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    JobConnectEndPoint* pJob = static_cast<JobConnectEndPoint*>(pContext->m_pPointer);
    JobConnectEndPoint& job = *pJob;
    job.SetState(STATE_READY);
    pJob->ReleaseRef();
}

// 0x00387FF8 (name is ours)
void nn::nex::JobConnectEndPoint::Connect()
{
    StationURL& url = *m_CurrentURL;
    ConnectionOrientedStream* pStream = NULL;
    qList<ConnectionOrientedStream*>& streams = m_pManager->m_StreamTable.m_Streams;
    for (qList<ConnectionOrientedStream*>::iterator it = streams.begin(); it != streams.end(); ++it) {
        if ((*it)->ResponsibleForURL(&url)) {
            pStream = *it;
            break;
        }
    }
    if (pStream != NULL) {
        EndPoint* pEndPoint = pStream->OpenEndPoint(&url);
        if (pEndPoint != NULL) {
            pEndPoint->RegisterEventHandler(m_pManager->m_pHandler);
            m_pEndPoint = pEndPoint;
            if (m_IsRouting && ByteSwap32(m_pManager->m_Address.m_SockAddr.m_Address) != 0) {
                // the end point goes through the routing station
                pEndPoint->SetMaxSilenceTime(static_cast<u32>(-1));
                pEndPoint->DisableKeepAlive();
                Router* pRouter = RootTransport::GetInstance()->GetRouter();
                pRouter->m_pStream->m_RoutingTable.Add(*pEndPoint->m_URL.GetInetAddress(), m_pManager->m_Address, true);
            }
            UserContext context;
            context.m_pPointer = this;
            m_Result = m_pEndPoint->_Connect(m_pConnectData, m_pReplyData, &JobConnectEndPoint::OnConnectCompleted, context, m_Timeout);
            if (m_Result.m_Code >= 0) {
                AcquireRef();
                SetState(STATE_SUSPENDED);
                SetStepInline(&JobConnectEndPoint::ProcessConnectResult, "");
                return;
            }
            m_pEndPoint->m_pStream->CloseEndPoint(m_pEndPoint);
            m_pEndPoint = NULL;
        }
    }
    NextURL();
}

// 0x0038828C (name is ours)
void nn::nex::JobConnectEndPoint::TryNextURL()
{
    if (Network::GetInstance() == NULL) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    if (m_CurrentURL == m_URLs.end()) {
        SetStepInline(&JobConnectEndPoint::SelectConnectionTechnique, "");
        return;
    }
    if (Network::GetInstance()->m_pNATTraversalEngine != NULL) {
        InetAddress via;
        const InetAddress* pAddress = m_CurrentURL->GetInetAddress();
        if (!RootTransport::GetInstance()->GetRouter()->m_pStream->m_RoutingTable.Find(*pAddress, via) &&
            (!m_IsRouting || ByteSwap32(m_pManager->m_Address.m_SockAddr.m_Address) == 0)) {
            StationURL& url = *m_CurrentURL;
            if ((s_UsesNATTraversalForRelay && url.GetParamValue(StationURLKey::RELAY, 0) != 0) ||
                ((url.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_BEHIND_NAT) && (url.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC))) {
                SetStepInline(&JobConnectEndPoint::StartNATTraversal, "");
                return;
            }
        }
    }
    SetStepInline(&JobConnectEndPoint::ResolveURL, "");
}

// 0x003884C8 slot 0x30 | fefates:bytes
void nn::nex::JobConnectEndPoint::CheckExceptions()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL || Core::GetInstance()->m_IsInterrupted || m_IsCancelled) {
        SetStepInline(&JobConnectEndPoint::CancelledJob, "");
    }
}

// 0x00388548 (name is ours)
void nn::nex::JobConnectEndPoint::FailJob()
{
    ReportNATTraversalResult(false);
    int code = m_IsFault8 ? RESULT_CONNECTION_REFUSED : RESULT_TRANSPORT_CLOSED;
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(CallContext::STATE_FAILURE, qResult(code), true);
    }
    SetState(STATE_COMPLETED);
}

// 0x003885F0 (name is ours)
void nn::nex::JobConnectEndPoint::TryConnectDirect()
{
    m_CurrentURL = m_URLs.begin();
    m_IsRouting = false;
    if (m_CurrentURL == m_URLs.end()) {
        SetStepInline(&JobConnectEndPoint::SelectConnectionTechnique, "");
    } else {
        SetStepInline(&JobConnectEndPoint::TryNextURL, "");
    }
}

// 0x00388694 (name is ours)
void nn::nex::JobConnectEndPoint::ResolveURL()
{
    m_ResolveContext.SetDeadline(GetDeadline(m_Timeout));
    if (!m_IsRouting) {
        ApplyUpdatedPort();
    }
    TransportAdapter::s_pInstance->ResolveAddress(&m_ResolveContext, &*m_CurrentURL);
    SetStepInline(&JobConnectEndPoint::WaitForURLResolution, "");
}

// 0x00388768 (name is ours)
void nn::nex::JobConnectEndPoint::RetryURL()
{
    if (Network::GetInstance() == NULL || Network::GetInstance()->m_pNATTraversalEngine == NULL) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    StationURL unused;
    if (!ApplyUpdatedPort()) {
        if (m_OriginalPort != 0) {
            m_CurrentURL->SetPortNumber(m_OriginalPort);
            m_OriginalPort = 0;
        }
        ++m_CurrentURL;
    }
    SetStepInline(&JobConnectEndPoint::TryNextURL, "");
}

// 0x00388870 (name is ours)
void nn::nex::JobConnectEndPoint::CancelledJob()
{
    if (m_pEndPoint != NULL) {
        m_pEndPoint->m_pStream->CloseEndPoint(m_pEndPoint);
        m_pEndPoint = NULL;
    }
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(CallContext::STATE_CANCELLED, qResult(RESULT_CANCELLED), true);
    }
    SetState(STATE_COMPLETED);
}

// 0x003888FC (name is ours)
void nn::nex::JobConnectEndPoint::SucceededJob()
{
    ReportNATTraversalResult(true);
    if (m_CurrentURL->GetParamValue(StationURLKey::CONNECTION_ID, 0) != 0) {
        // the end point gets the connection id of the URL
        EndPoint* pEndPoint = m_pEndPoint;
        u32 connectionId = m_CurrentURL->GetParamValue(StationURLKey::CONNECTION_ID, 0);
        if (pEndPoint->m_pStream != NULL) {
            if (pEndPoint->m_ConnectionId != 0) {
                pEndPoint->m_pStream->UnregisterConnectionID(pEndPoint->m_ConnectionId, pEndPoint);
            }
            if (connectionId != 0) {
                pEndPoint->m_pStream->RegisterConnectionID(connectionId, pEndPoint);
            }
        }
        pEndPoint->m_ConnectionId = connectionId;
    }
    *m_ppEndPoint = m_pEndPoint;
    m_pEndPoint = NULL;
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(CallContext::STATE_SUCCESS, qResult(qResult::SUCCESS), true);
    }
    SetState(STATE_COMPLETED);
}

// 0x00388A08 (name is ours)
void nn::nex::JobConnectEndPoint::StartNATTraversal()
{
    if (Network::GetInstance() == NULL || Network::GetInstance()->m_pNATTraversalEngine == NULL) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    bool isWaiting;
    if (m_IsPassive) {
        // the peer probes: a reply of a probe until now is enough
        NATTraversalEngine* pEngine = Network::GetInstance()->m_pNATTraversalEngine;
        StationURL& url = *m_CurrentURL;
        URLProbe* pProbe;
        s32 result = -1;
        {
            ScopedCS lock(Scheduler::GetInstance()->m_Lock);
            pProbe = pEngine->m_FinishedProbes.FindProbe(url);
            if (pProbe != NULL) {
                result = pProbe->m_Result;
            }
        }
        isWaiting = pProbe == NULL || result == -1;
    } else {
        isWaiting = Network::GetInstance()->m_pNATTraversalEngine->PrepareNATTraversal(*m_CurrentURL);
    }
    if (isWaiting) {
        m_ProbeDeadline = GetDeadline(RootTransport::s_CheckAndRelayTimeout);
        SetStepInline(&JobConnectEndPoint::WaitForNATTraversal, "");
    } else {
        SetStepInline(&JobConnectEndPoint::ResolveURL, "");
    }
}

// 0x00388C24 (name is ours)
void nn::nex::JobConnectEndPoint::WaitForNATTraversal()
{
    if (Network::GetInstance() == NULL || Network::GetInstance()->m_pNATTraversalEngine == NULL) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    NATTraversalEngine* pEngine = Network::GetInstance()->m_pNATTraversalEngine;
    StationURL& url = *m_CurrentURL;
    URLProbe* pProbe;
    s32 result = -1;
    {
        ScopedCS lock(Scheduler::GetInstance()->m_Lock);
        pProbe = pEngine->m_FinishedProbes.FindProbe(url);
        if (pProbe != NULL) {
            result = pProbe->m_Result;
        }
    }
    if (pProbe != NULL && result != -1) {
        m_Rtt = result;
        SetStepInline(&JobConnectEndPoint::ResolveURL, "");
        return;
    }
    if (m_ProbeDeadline < SystemClock::GetTime() || (!m_IsPassive && pEngine->IsProbeFailed(url))) {
        NextURL();
        return;
    }
    SetState(STATE_WAITING);
    m_WaitTime = WAIT_TIME;
}

// 0x00388E20 slot 0x28 (name is ours)
void nn::nex::JobConnectEndPoint::vf_0x28()
{
    CancelJob();
}

// 0x00388E2C | fefates:bytes [tier B]
void nn::nex::JobConnectEndPoint::TryConnectViaRouting()
{
    m_CurrentURL = m_URLs.begin();
    m_IsRouting = true;
    SetStepInline(&JobConnectEndPoint::TryNextURL, "");
}

// 0x00388E90 | fefates:bytes [tier B]
void nn::nex::JobConnectEndPoint::WaitForURLResolution()
{
    switch (m_ResolveContext.m_State) {
    case CallContext::STATE_CALL_IN_PROGRESS:
        SetState(STATE_WAITING);
        m_WaitTime = WAIT_TIME;
        return;
    case CallContext::STATE_SUCCESS:
        SetStepInline(&JobConnectEndPoint::Connect, "");
        break;
    default:
        NextURL();
        break;
    }
    m_ResolveContext.Reset();
}

// 0x00388F8C slot 0x10 | fefates:bytes
void nn::nex::JobConnectEndPoint::TestSuspendedJobState()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) != NULL && Core::GetInstance()->m_IsInterrupted) {
        // nothing to do in this build
    }
}

// 0x00388FB8 (name is ours)
bool nn::nex::JobConnectEndPoint::ApplyUpdatedPort()
{
    if (Network::GetInstance()->m_pNATTraversalEngine == NULL) {
        return false;
    }
    StationURL updated;
    StationURL& url = *m_CurrentURL;
    if (Network::GetInstance()->m_pNATTraversalEngine->GetUpdatedURL(url, &updated) && url.GetPortNumber() != updated.GetPortNumber()) {
        m_OriginalPort = m_CurrentURL->GetPortNumber();
        m_CurrentURL->SetPortNumber(updated.GetPortNumber());
        return true;
    }
    return false;
}

// 0x003890E0 (name is ours)
void nn::nex::JobConnectEndPoint::ProcessConnectResult()
{
    if (m_Result.m_Code >= 0) {
        SetStepInline(&JobConnectEndPoint::SucceededJob, "");
        return;
    }
    if (m_pEndPoint->IsConnected()) {
        UserContext context;
        context.m_pPointer = this;
        qResult result = m_pEndPoint->_Disconnect(&JobConnectEndPoint::OnDisconnectCompleted, context, ConnectionManager::s_DisconnectTimeout);
        if (result.m_Code >= 0) {
            AcquireRef();
            SetState(STATE_SUSPENDED);
        }
    }
    SetStepInline(&JobConnectEndPoint::ProcessDisconnectResult, "");
}

// 0x003891FC (name is ours)
void nn::nex::JobConnectEndPoint::ProcessDisconnectResult()
{
    if (m_pEndPoint->GetSignaledFaultError() == FAULT_ERROR_REFUSED) {
        m_IsFault8 = true;
    }
    m_pEndPoint->m_pStream->CloseEndPoint(m_pEndPoint);
    m_pEndPoint = NULL;
    if (Network::GetInstance() == NULL) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    if (Network::GetInstance()->m_pNATTraversalEngine != NULL) {
        SetStepInline(&JobConnectEndPoint::RetryURL, "");
        return;
    }
    NextURL();
}

// 0x0038934C | fefates:bytes-fuzzy [tier B]
void nn::nex::JobConnectEndPoint::ReportNATTraversalResult(bool isSucceeded)
{
    if (Network::GetInstance() == NULL || Network::GetInstance()->m_pNATTraversalEngine == NULL || m_IsPassive) {
        return;
    }
    NATTraversalEngine* pEngine = Network::GetInstance()->m_pNATTraversalEngine;
    u32 rvcid = 0;
    for (qList<StationURL>::iterator it = m_URLs.begin(); it != m_URLs.end(); ++it) {
        if (it->GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) != 0) {
            rvcid = it->GetParamValue(StationURLKey::RV_CONNECTION_ID, 0);
            break;
        }
    }
    if (pEngine == NULL || rvcid == 0) {
        return;
    }
    u32 cid = rvcid;
    bool isSucceededCopy = isSucceeded;
    u32 rtt = m_Rtt;
    if (pEngine->m_pRelayInterface != NULL) {
        NATTraversalResult detail = pEngine->GetNATTraversalResult(rvcid);
        pEngine->m_pRelayInterface->ReportNATTraversalResultDetail(cid, isSucceededCopy, detail, rtt);
    }
}

// 0x00389450 | fefates:bytes [tier B]
void nn::nex::JobConnectEndPoint::SelectConnectionTechnique()
{
    if (m_Techniques.size() == 0) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    SetStepInline(m_Techniques.front());
    m_Techniques.erase(m_Techniques.begin());
}

// 0x00389530 slot 0x34 | fefates:bytes
void nn::nex::JobConnectEndPoint::Trace(unsigned long long flags)
{
    // (the URLs are traced in the debug build)
    for (qList<StationURL>::const_iterator it = m_URLs.begin(); it != m_URLs.end(); ++it) {
        // nothing to do
    }
}

// 0x00389548 (name is ours)
void nn::nex::JobConnectEndPoint::SortURLs()
{
    if (Network::GetInstance() == NULL) {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
        return;
    }
    Network* pNetwork = Network::GetInstance();
    {
        ScopedCS lock(pNetwork->m_StationUrls.m_Lock);
        TransportAdapter::s_pInstance->SortAndFilterTargetURLs(pNetwork->m_StationUrls, &m_URLs);
    }
    if (m_URLs.size() == 0 || m_Techniques.size() == 0) {
        m_Timeout = 0;
    }
    SetStepInline(&JobConnectEndPoint::SelectConnectionTechnique, "");
}

// 0x00389644 slot 0x24 | fefates:bytes
void nn::nex::JobConnectEndPoint::CancelJob()
{
    if (m_IsCancelled) {
        return;
    }
    Trace(TRACE_FLAG);
    m_IsCancelled = true;
    if (m_pEndPoint != NULL && m_pEndPoint->IsConnecting()) {
        m_pEndPoint->SetConnectionState(static_cast<EndPoint::_ConnectionState>(0));
    }
    if (m_pSubJob != NULL) {
        m_pSubJob->CancelJob();
    }
}

// 0x003896CC
nn::nex::JobConnectEndPoint::JobConnectEndPoint(nn::nex::Job::JobType type, nn::nex::ConnectionManager* pManager, unsigned int callContextId, nn::nex::Buffer* pConnectData,
                                                nn::nex::Buffer* pReplyData, const nn::nex::qList<nn::nex::StationURL>& urls, nn::nex::EndPoint** ppEndPoint, unsigned int timeout,
                                                bool unknown)
    : StepSequenceJob(type, DebugString()), m_Use(&pManager->m_State), m_pEndPoint(NULL), m_pManager(pManager), m_Unknown0x90(0), m_Unknown0x94(0), m_Timeout(timeout),
      m_Unknown0xB4(0), m_CallContextId(callContextId), m_pConnectData(pConnectData), m_pReplyData(pReplyData), m_ppEndPoint(ppEndPoint), m_ProbeDeadline(), m_URLs(urls),
      m_IsRouting(false), m_OriginalPort(0), m_CurrentURL(m_URLs.end()), m_IsPassive(unknown), m_IsCancelled(false), m_pSubJob(NULL), m_Rtt(0), m_IsFault8(false)
{
    m_TraceFlags = TRACE_FLAG;
    if (m_pConnectData != NULL) {
        m_pConnectData->AcquireRef();
    }
    if (m_pReplyData != NULL) {
        m_pReplyData->AcquireRef();
    }
    m_Result = qResult(qResult::SUCCESS);
    if (m_pManager->m_Unknown0x74) {
        m_Techniques.push_back(Step(&JobConnectEndPoint::TryConnectDirect, ""));
    }
    if (m_pManager->m_IsRoutingEnabled && (ByteSwap32(m_pManager->m_Address.m_SockAddr.m_Address) != 0 || !m_pManager->m_Unknown0x74)) {
        m_Techniques.push_back(Step(&JobConnectEndPoint::TryConnectViaRouting, ""));
    }
    if (m_URLs.size() != 0) {
        SetStepInline(&JobConnectEndPoint::SortURLs, "");
    } else {
        SetStepInline(&JobConnectEndPoint::FailJob, "");
    }
}

// 0x00389A60 slot 0x00 | fefates:bytes
// 0x00389A30 (deleting dtor)
nn::nex::JobConnectEndPoint::~JobConnectEndPoint()
{
    if (m_pConnectData != NULL) {
        m_pConnectData->ReleaseRef();
    }
    if (m_pReplyData != NULL) {
        m_pReplyData->ReleaseRef();
    }
}

} // namespace nex
} // namespace nn

