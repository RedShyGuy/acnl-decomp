#include "nn/nex/nex_JobCheckAndRelay.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_CriticalSection.h"
#include "nn/nex/nex_InetAddress.h"
#include "nn/nex/nex_NATProperties.h"
#include "nn/nex/nex_NATRelayInterface.h"
#include "nn/nex/nex_NATTraversalEngine.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_RootTransport.h"
#include "nn/nex/nex_Scheduler.h"

namespace nn {
namespace nex {
namespace {
// the time of the check of the public port (ms)
const int PUBLIC_PORT_TIMEOUT = 5000;

} // namespace

// 0x0037F2D4 (name is ours)
void nn::nex::JobCheckAndRelay::Fail()
{
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(CallContext::STATE_FAILURE, qResult(qResult::FAILURE), false);
        Job* pJob = this;
        pJob->SetState(STATE_COMPLETED);
        return;
    }
    SetState(STATE_COMPLETED);
}

// 0x0037F350 (name is ours)
void nn::nex::JobCheckAndRelay::WaitForPublicPort()
{
    if (RootTransport::GetInstance() == NULL || Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL ||
        m_Deadline < SystemClock::GetTime()) {
        SetStepInline(&JobCheckAndRelay::Fail, "");
        return;
    }
    if (m_Context.m_State == CallContext::STATE_SUCCESS) {
        NATProperties properties = RootTransport::GetInstance()->GetNATProperties();
        SetStepInline(&JobCheckAndRelay::SendProbeRequest, "");
        return;
    }
    if (m_Context.m_State == CallContext::STATE_FAILURE) {
        SetStepInline(&JobCheckAndRelay::Fail, "");
    }
    SetState(STATE_WAITING);
    m_WaitTime = WAIT_TIME;
}

// 0x0037F4C4 (name is ours)
void nn::nex::JobCheckAndRelay::WaitForProbes()
{
    if (Network::GetInstance() == NULL) {
        SetStepInline(&JobCheckAndRelay::Fail, "");
        return;
    }
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext == NULL) {
        SetStepInline(&JobCheckAndRelay::Fail, "");
        return;
    }
    if (m_Deadline < SystemClock::GetTime()) {
        SetStepInline(&JobCheckAndRelay::Fail, "");
        return;
    }
    NATTraversalEngine* pEngine = Network::GetInstance()->m_pNATTraversalEngine;
    bool isFailed = true;
    bool isSucceeded = false;
    for (qList<StationURL>::iterator it = m_URLs.begin(); it != m_URLs.end(); ++it) {
        u32 rvcid = it->GetParamValue(StationURLKey::RV_CONNECTION_ID, 0);
        URLProbe* pProbe = NULL;
        s32 result = -1;
        {
            ScopedCS lock(Scheduler::GetInstance()->m_Lock);
            for (qList<URLProbe>::iterator itProbe = pEngine->m_FinishedProbes.begin(); itProbe != pEngine->m_FinishedProbes.end(); ++itProbe) {
                if (itProbe->m_URL.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) == rvcid) {
                    pProbe = &*itProbe;
                    break;
                }
            }
            if (pProbe != NULL) {
                result = pProbe->m_Result;
            }
        }
        if (pProbe != NULL && result != -1) {
            isSucceeded = true;
        }
        if (!pEngine->IsProbeFailed(*it)) {
            isFailed = false;
        }
    }
    if (isSucceeded) {
        pContext->SetStateImpl(CallContext::STATE_SUCCESS, qResult(qResult::SUCCESS), true);
        SetState(STATE_COMPLETED);
        return;
    }
    if (isFailed) {
        SetStepInline(&JobCheckAndRelay::Fail, "");
        return;
    }
    SetState(STATE_WAITING);
    m_WaitTime = WAIT_TIME;
}

// 0x0037F768 (name is ours)
void nn::nex::JobCheckAndRelay::CheckPublicPort()
{
    if (Network::GetInstance() != NULL && Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) != NULL) {
        NATRelayInterface* pInterface = Network::GetInstance()->m_pNATTraversalEngine->m_pRelayInterface;
        if (pInterface != NULL) {
            InetAddress address;
            pInterface->CheckCurrentPublicPort(&m_Context, address, true);
            Core::GetInstance()->GetCallContextRegister()->m_Associations.insert(std::pair<const u32, u32>(m_CallContextId, m_Context.m_Id));
            SetStepInline(&JobCheckAndRelay::WaitForPublicPort, "");
            m_Deadline = SystemClock::GetTime() + PUBLIC_PORT_TIMEOUT;
            return;
        }
    }
    SetStepInline(&JobCheckAndRelay::Fail, "");
}

// 0x0037F8A8 (name is ours)
void nn::nex::JobCheckAndRelay::SendProbeRequest()
{
    if (Network::GetInstance() != NULL && RootTransport::GetInstance() != NULL &&
        Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) != NULL) {
        NATTraversalEngine* pEngine = Network::GetInstance()->m_pNATTraversalEngine;
        NATRelayInterface* pInterface = pEngine->m_pRelayInterface;
        if (pInterface != NULL) {
            NATProperties properties = RootTransport::GetInstance()->GetNATProperties();
            // the NAT maps the next destination to the next port
            m_URL.SetPortNumber(static_cast<u16>(properties.m_PublicPort + properties.m_PortIncrement));
            pInterface->RelayProbeRequest(m_URLs, m_URL);
            if (m_URL.GetParamValue(StationURLKey::PROBE_REQUEST_INITIATION, 0) == 0) {
                pEngine->StartSendProbe(m_URLs.front());
            }
            SetStepInline(&JobCheckAndRelay::WaitForProbes, "");
            m_Deadline = SystemClock::GetTime() + Network::GetInstance()->m_pRootTransport->GetCheckAndRelayTimeout();
            return;
        }
    }
    SetStepInline(&JobCheckAndRelay::Fail, "");
}

// 0x0037FAD4 slot 0x00
// 0x0037FA80 (deleting dtor)
nn::nex::JobCheckAndRelay::~JobCheckAndRelay()
{
    // nothing to do
}

} // namespace nex
} // namespace nn
