#include "nn/nex/nex_JobBackEndServicesLogout.h"
#include "nn/nex/nex_AuthenticationClient.h"
#include "nn/nex/nex_BackEndServices.h"
#include "nn/nex/nex_ConnectionManager.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_SecureConnectionClient.h"
#include "nn/nex/nex_StreamManager.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {

// (the order of the definitions is the order of their step constants in .constdata)
// (name is ours; not in the binary, its step constants are in .constdata)
void nn::nex::JobBackEndServicesLogout::DisconnectFromAuthenticationService()
{
    if (m_pBackEndServices->m_pCredentials->m_pSecureConnection == NULL) {
        SetStep(Step(&JobBackEndServicesLogout::CompleteLogoutFailure, ""));
        return;
    }
    SetToSuspended();
    ResumeOnCallCompletion(&m_CallContext, new Step(&JobBackEndServicesLogout::ProcessAuthDisconnectionResult, ""));
}

// 0x003B2778 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::ProcessAuthDisconnectionResult()
{
    if (m_CallContext.m_State != CallContext::STATE_SUCCESS) {
        SetStep(Step(&JobBackEndServicesLogout::CompleteLogoutFailure, ""));
    } else {
        m_pBackEndServices->GetAuthenticationClient()->m_PrincipalId = 0;
        m_pBackEndServices->GetAuthenticationClient()->Unbind();
        m_pBackEndServices->m_pCredentials->m_pSecureConnection = NULL;
        SetStep(Step(&JobBackEndServicesLogout::DisconnectFromSecureConnectionService, ""));
    }
    m_CallContext.Reset();
}

// 0x003B2954 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::DisconnectFromSecureConnectionService()
{
    Credentials* pCredentials = m_pBackEndServices->m_pCredentials;
    if (pCredentials->m_pConnection == NULL) {
        SetStep(Step(&JobBackEndServicesLogout::RemoveStationURLs, ""));
        return;
    }
    StreamManager* pStreamManager = pCredentials != NULL ? pCredentials->m_pStreamManager : NULL;
    if (!pStreamManager->m_pConnectionManager->Disconnect(&m_CallContext, pCredentials->m_pConnection)) {
        SetStep(Step(&JobBackEndServicesLogout::ProcessSecConnDisconnectionResult, ""));
        return;
    }
    SetToSuspended();
    ResumeOnCallCompletion(&m_CallContext, new Step(&JobBackEndServicesLogout::ProcessSecConnDisconnectionResult, ""));
}

// 0x003B28B8 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::ProcessSecConnDisconnectionResult()
{
    m_pBackEndServices->GetSecureConnectionClient()->Unbind();
    m_pBackEndServices->m_pCredentials->m_pConnection = NULL;
    m_pBackEndServices->UnregisterServerProtocols();
    m_pBackEndServices->m_URL = StationURL();
    SetStep(Step(&JobBackEndServicesLogout::RemoveStationURLs, ""));
}

// 0x003B25A0 (name is ours)
void nn::nex::JobBackEndServicesLogout::RemoveStationURLs()
{
    u32 connectionId = m_pCredentials->m_ConnectionId;
    if (connectionId != 0 && Network::GetInstance() != NULL) {
        qProtectedList<StationURL>& urls = Network::GetInstance()->m_StationUrls;
        ScopedCS lock(urls.m_Lock);
        for (qList<StationURL>::iterator it = urls.m_List.begin(); it != urls.m_List.end();) {
            if (it->GetRVConnectionID() != connectionId) {
                ++it;
            } else if ((it->GetType() & 2) != 0) {
                it = urls.m_List.erase(it);
            } else {
                it->SetRVConnectionID(0);
                ++it;
            }
        }
    }
    StreamManager* pStreamManager = m_pCredentials->m_pStreamManager;
    if (pStreamManager != NULL) {
        m_pCredentials->m_pStreamManager = NULL;
        m_pStreamManager = pStreamManager;
        SetStep(Step(&JobBackEndServicesLogout::TerminateStreamManager, ""));
    } else {
        SetStep(Step(&JobBackEndServicesLogout::CompleteLogout, ""));
    }
}

// 0x003B2720 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::TerminateStreamManager()
{
    m_pStreamManager->Terminate();
    SetStep(Step(&JobBackEndServicesLogout::WaitForStreamManagerTermination, ""));
}

// 0x003B282C | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::WaitForStreamManagerTermination()
{
    if (!m_pStreamManager->IsTerminated()) {
        SetToWaiting(WAIT_TIME);
        return;
    }
    delete m_pStreamManager;
    m_pStreamManager = NULL;
    SetStep(Step(&JobBackEndServicesLogout::CompleteLogout, ""));
}

// 0x003B24C0 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::CompleteLogout()
{
    m_pBackEndServices->PostLogoutCleanup();
    SetToComplete();
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(CallContext::STATE_SUCCESS, qResult(RESULT_SUCCESS), true);
    }
}

// 0x003B2530 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogout::CompleteLogoutFailure()
{
    m_pBackEndServices->PostLogoutCleanup();
    SetToComplete();
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        pContext->SetStateImpl(CallContext::STATE_FAILURE, qResult(RESULT_FAILURE), false);
    }
}

// 0x003B2A6C slot 0x00
// 0x003B2A48 (deleting dtor)
nn::nex::JobBackEndServicesLogout::~JobBackEndServicesLogout()
{
    // nothing to do
}

} // namespace nex
} // namespace nn
