#include "nn/nex/nex_JobBackEndServicesLogin.h"
#include "nn/nex/nex_AuthenticationClient.h"
#include "nn/nex/nex_BackEndServices.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_ClientProtocolRequestBroker.h"
#include "nn/nex/nex_ClientStreamManager.h"
#include "nn/nex/nex_ConnectionManager.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_Credentials.h"
#include "nn/nex/nex_EndPoint.h"
#include "nn/nex/nex_PRUDPStream.h"
#include "nn/nex/nex_JobConnectEndPoint.h"
#include "nn/nex/nex_JobLogin.h"
#include "nn/nex/nex_MemoryManager.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_RootTransport.h"
#include "nn/nex/nex_SecureConnectionClient.h"
#include "nn/nex/nex_SecureStream.h"
#include "nn/nex/nex_StreamManager.h"
#include "nn/nex/nex_StringStream.h"
#include "nn/nex/nex_ResultCodes.h"

#include <string.h>

namespace nn {
namespace nex {
// 0x003AF97C | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::CompleteJob(nn::nex::qResult result)
{
    m_Result = result;
    if (!m_Result && m_pBackEndServices->m_pCredentials != NULL) {
        m_CallContext.Reset();
        if (m_pBackEndServices->LogoutImpl(&m_CallContext, m_pBackEndServices->m_pCredentials)) {
            SetToSuspended();
            ResumeOnCallCompletion(&m_CallContext, new Step(&JobBackEndServicesLogin::CompleteLogout, ""));
            return;
        }
    }
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        if (m_pResult != NULL) {
            *m_pResult = m_Result;
        }
        if (m_Result) {
            *m_ppCredentials = m_pBackEndServices->m_pCredentials;
            pContext->SignalSuccess(m_Result);
        } else {
            pContext->SignalFailure(m_Result);
        }
    }
    SetToComplete();
}

// 0x003AFACC (name is ours)
void nn::nex::JobBackEndServicesLogin::LoginToAuthenticationService()
{
    if (StreamManager::GetSecureStream(m_pBackEndServices->m_pCredentials)->m_pCredentials != NULL) {
        CompleteJob(qResult(RESULT_CONNECTION_FAILURE));
        return;
    }
    AuthenticationClient* pClient = m_pBackEndServices->GetAuthenticationClient();
    m_ProtocolCallContext.m_Deadline = m_Deadline;
    if (!pClient->Login(&m_ProtocolCallContext, &m_LoginResult, m_Name, m_pPassword, &m_ConnectionData, m_pServerName, m_pData)) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    SetToSuspended();
    ResumeOnCallCompletion(&m_ProtocolCallContext, new Step(&JobBackEndServicesLogin::ProcessAuthenticationResult, ""));
}

// 0x003AFC10 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::RegisterURLs()
{
    m_ProtocolCallContext.Reset();
    m_ProtocolCallContext.m_Deadline = m_Deadline;
    SecureConnectionClient* pClient = m_pBackEndServices->GetSecureConnectionClient();
    bool isCalled;
    {
        qList<StationURL> urls;
        pClient->PrepareURLs(urls);
        if (g_LoginCustomData.m_pObject != NULL) {
            isCalled = pClient->m_Protocol.CallRegisterEx(&m_ProtocolCallContext, &m_LoginResult, urls, &pClient->m_pDefaultCredentials->m_ConnectionId, &m_URL,
                                                          g_LoginCustomData);
        } else {
            isCalled = pClient->m_Protocol.CallRegister(&m_ProtocolCallContext, &m_LoginResult, urls, &pClient->m_pDefaultCredentials->m_ConnectionId, &m_URL);
        }
    }
    if (!isCalled) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    SetToSuspended();
    ResumeOnCallCompletion(&m_ProtocolCallContext, new Step(&JobBackEndServicesLogin::ProcessRegistrationResult, ""));
}

// 0x003AFD58 (name is ours)
void nn::nex::JobBackEndServicesLogin::ProcessRegistrationResult()
{
    if (m_pBackEndServices->GetAuthenticationClient()->m_PrincipalId != GUEST_PRINCIPAL_ID) {
        if (m_ProtocolCallContext.m_State != CallContext::STATE_SUCCESS) {
            CompleteJob(m_ProtocolCallContext.m_Result);
            return;
        }
        bool isSuccess = false;
        if (m_LoginResult.Equals(isSuccess)) {
            CompleteJob(m_LoginResult);
            return;
        }
    }
    m_URL.SetRVConnectionID(m_pBackEndServices->m_pCredentials->m_ConnectionId);
    m_URL.SetPlatformType();
    if (m_pBackEndServices->m_UpdatesStationURLs) {
        qProtectedList<StationURL>& urls = Network::GetInstance()->m_StationUrls;
        ScopedCS lock(urls.m_Lock);
        for (qList<StationURL>::iterator it = urls.m_List.begin(); it != urls.m_List.end(); ++it) {
            StationURL& url = *it;
            if ((url.GetType() & 2) == 0) {
                url.SetRVConnectionID(m_URL.GetRVConnectionID());
            }
            if (String::IsEqual(url.GetAddress().m_pString, m_URL.GetAddress().m_pString)) {
                url.SetType(m_URL.GetType());
                url.SetRVConnectionID(m_URL.GetRVConnectionID());
                m_URL.SetPortNumber(url.GetPortNumber());
            }
        }
        Network::GetInstance()->AddStationURL(m_URL);
    }
    m_pBackEndServices->m_URL = m_URL;
    m_pBackEndServices->RegisterServerProtocols();
    SetStep(Step(&JobBackEndServicesLogin::DisconnectFromAuthenticationService, ""));
}

// 0x003AFFA0 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::CompleteLogout()
{
    CompleteJob(m_Result);
}

// 0x003AFFC4 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::ValidateArguments()
{
    if (m_Name.GetLength() == 0 || m_pPassword == NULL) {
        CompleteJob(qResult(RESULT_INVALID_ARGUMENT));
        return;
    }
    SetStep(Step(&JobBackEndServicesLogin::ConnectToAuthenticationService, ""));
}

// 0x003B0050 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::ProcessAuthConnectionResult()
{
    if (m_pConnectJob != NULL) {
        m_pConnectJob->ReleaseRef();
        m_pConnectJob = NULL;
    }
    if (m_CallContext.m_State != CallContext::STATE_SUCCESS) {
        if (m_pAuthenticationEndPoint != NULL) {
            m_pAuthenticationEndPoint->Close();
            m_pAuthenticationEndPoint = NULL;
        }
        CompleteJob(m_CallContext.m_Result);
        return;
    }
    m_pBackEndServices->m_pCredentials->m_pSecureConnection = m_pAuthenticationEndPoint;
    m_pBackEndServices->GetAuthenticationClient()->SetDefaultCredentials(m_pBackEndServices->m_pCredentials);
    SetStep(Step(&JobBackEndServicesLogin::LoginToAuthenticationService, ""));
}

// 0x003B0150 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::ProcessAuthenticationResult()
{
    if (m_IsCancelled) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    bool isSuccess = true;
    if (m_ProtocolCallContext.m_State != CallContext::STATE_SUCCESS || !m_LoginResult.Equals(isSuccess)) {
        CompleteJob(m_LoginResult);
        return;
    }
    m_pBackEndServices->m_pCredentials->m_PrincipalId = m_pBackEndServices->GetAuthenticationClient()->m_PrincipalId;
    Credentials* pCredentials = m_pBackEndServices->m_pCredentials;
    SecureStream* pStream = StreamManager::GetSecureStream(pCredentials);
    pStream->m_pCredentials = pCredentials;
    pStream->m_pAuthenticationClient->SetDefaultCredentials(pCredentials);
    pStream->m_pSecureConnectionClient->SetDefaultCredentials(pStream->m_pCredentials);
    RVClientCore* pCore = RVClientCore::GetInstance();
    pCore->m_ServerTime = m_ConnectionData.m_currentUTCTime.ToEpochTime();
    pCore->m_LoginTime = Time::GetTime();
    SetStep(Step(&JobBackEndServicesLogin::ConnectToSecureConnectionService, ""));
}

// 0x003B0298 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::ConnectToAuthenticationService()
{
    StringStream stream;
    stream << L"prudp:/address=" << m_Address << L";port=" << static_cast<int>(m_Port) << L";stream=" << static_cast<int>(SECURE_STREAM_TYPE)
           << L";sid=" << BackEndServices::SERVER_SESSION_ID << L";type=" << BackEndServices::SERVER_URL_TYPE;
    StationURL url(stream.m_pBuffer);
    StreamManager* pStreamManager = CreateStreamManager();
    if (pStreamManager != NULL) {
        m_pBackEndServices->m_pCredentials->m_pStreamManager = pStreamManager;
        pStreamManager->SetCredentials(m_pBackEndServices->m_pCredentials);
        Credentials* pCredentials = m_pBackEndServices->m_pCredentials;
        pCredentials->m_Password = String(m_pPassword);
        m_pBackEndServices->m_pCredentials->m_Name = m_Name;
        m_CallContext.Reset();
        u32 timeout = Time::ConvertDeadlineToTimeout(m_Deadline);
        if (StreamManager::GetConnectionManager(m_pBackEndServices->m_pCredentials)->Connect(&m_CallContext, url, &m_pAuthenticationEndPoint, timeout, &m_pConnectJob)) {
            m_pConnectJob->AcquireRef();
            SetToSuspended();
            ResumeOnCallCompletion(&m_CallContext, new Step(&JobBackEndServicesLogin::ProcessAuthConnectionResult, ""));
            return;
        }
    }
    CompleteJob(qResult(RESULT_CALL_FAILED));
}

// 0x003B04F8 (name is ours)
void nn::nex::JobBackEndServicesLogin::CompleteLogin()
{
    CompleteJob(qResult(RESULT_SUCCESS));
}

// 0x003B0530 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::ProcessSecConnConnectionResult()
{
    if (m_pConnectJob != NULL) {
        m_pConnectJob->ReleaseRef();
        m_pConnectJob = NULL;
    }
    if (m_CallContext.m_State != CallContext::STATE_SUCCESS) {
        if (m_pSecureEndPoint != NULL) {
            m_pSecureEndPoint->Close();
            m_pSecureEndPoint = NULL;
        }
        CompleteJob(m_CallContext.m_Result);
        return;
    }
    m_pBackEndServices->m_pCredentials->m_pConnection = m_pSecureEndPoint;
    m_pBackEndServices->GetSecureConnectionClient()->Bind(m_pBackEndServices->m_pCredentials);
    SetStep(Step(&JobBackEndServicesLogin::RegisterURLs, ""));
}

// 0x003B0638 | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::ConnectToSecureConnectionService()
{
    if (m_pBackEndServices->GetAuthenticationClient()->m_PrincipalId == GUEST_PRINCIPAL_ID) {
        m_pBackEndServices->m_pCredentials->m_ConnectionId = 1;
        SetStep(Step(&JobBackEndServicesLogin::ProcessRegistrationResult, ""));
        return;
    }
    String text;
    StationURL url;
    if (m_ConnectionData.m_urlRegularProtocols != StationURL(L"")) {
        url = m_ConnectionData.m_urlRegularProtocols;
    } else {
        // the secure server is on the next port of the authentication server
        text.Format(L"prudps:/address=%ls;port=%d;stream=%d;sid=%d;PID=%d;CID=1;type=%d", m_Address.m_pString, m_Port + 1, SECURE_STREAM_TYPE, BackEndServices::SERVER_SESSION_ID,
                    GUEST_PRINCIPAL_ID, BackEndServices::SERVER_URL_TYPE);
        url = text;
    }
    m_CallContext.Reset();
    Time deadline = m_Deadline;
    u32 timeout = Time::ConvertDeadlineToTimeout(deadline);
    if (!StreamManager::GetConnectionManager(m_pBackEndServices->m_pCredentials)->Connect(&m_CallContext, url, &m_pSecureEndPoint, timeout, &m_pConnectJob)) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    m_pConnectJob->AcquireRef();
    SetToSuspended();
    ResumeOnCallCompletion(&m_CallContext, new Step(&JobBackEndServicesLogin::ProcessSecConnConnectionResult, ""));
}

// 0x003B083C | fefates:bytes [tier B]
void nn::nex::JobBackEndServicesLogin::DisconnectFromAuthenticationService()
{
    EndPoint* pEndPoint = m_pBackEndServices->m_pCredentials->m_pSecureConnection;
    m_pBackEndServices->m_pCredentials->m_pSecureConnection = m_pSecureEndPoint;
    m_pBackEndServices->GetAuthenticationClient()->SetDefaultCredentials(m_pBackEndServices->m_pCredentials);
    m_pAuthenticationEndPoint = NULL;
    m_CallContext.Reset();
    m_CallContext.m_Deadline = m_Deadline;
    if (!StreamManager::GetConnectionManager(m_pBackEndServices->m_pCredentials)->Disconnect(&m_CallContext, pEndPoint)) {
        CompleteJob(qResult(RESULT_SUCCESS));
        return;
    }
    SetToSuspended();
    ResumeOnCallCompletion(&m_CallContext, new Step(&JobBackEndServicesLogin::CompleteLogin, ""));
}

// 0x003B0940 slot 0x24 | fefates:bytes
void nn::nex::JobBackEndServicesLogin::CancelJob()
{
    // the reason of the fault of the end points (EndPoint::SignalFaultEvent)
    const unsigned int FAULT_CANCELLED = 6;
    if (m_IsCancelled) {
        return;
    }
    m_IsCancelled = true;
    if (m_pConnectJob != NULL) {
        m_pConnectJob->CancelJob();
        m_pConnectJob->ReleaseRef();
        m_pConnectJob = NULL;
    }
    if (m_pAuthenticationEndPoint != NULL) {
        m_pAuthenticationEndPoint->SignalFaultEvent(FAULT_CANCELLED, true);
    }
    if (m_pSecureEndPoint != NULL) {
        m_pSecureEndPoint->SignalFaultEvent(FAULT_CANCELLED, true);
    }
}

// 0x003B0A04 | fefates:bytes-fuzzy [tier B]
nn::nex::JobBackEndServicesLogin::JobBackEndServicesLogin(unsigned int callContextId, nn::nex::BackEndServices* pBackEndServices, nn::nex::qResult* pResult,
                                                          const nn::nex::String& name, const char* pPassword, const wchar_t* pAddress, unsigned short port,
                                                          nn::nex::Credentials** ppCredentials, nn::nex::String* pServerName,
                                                          nn::nex::AnyObjectHolder<nn::nex::Data, nn::nex::String>* pData, int timeout,
                                                          nn::nex::StreamManager* (*pCreateStreamManager)())
    : StepSequenceJob(static_cast<JobType>(2), DebugString()), m_CallContextId(callContextId), m_Name(name), m_Address(pAddress), m_Port(port),
      m_ppCredentials(ppCredentials), m_pBackEndServices(pBackEndServices), m_pResult(pResult), m_pServerName(pServerName), m_pData(pData), m_pConnectJob(NULL),
      m_pAuthenticationEndPoint(NULL), m_pSecureEndPoint(NULL), m_Deadline(Time::ConvertTimeoutToDeadline(timeout)), m_IsCancelled(false),
      m_pCreateStreamManager(pCreateStreamManager)
{
    m_TraceFlags = 4;
    m_pPassword = NULL;
    if (pPassword != NULL) {
        m_pPassword = NewArray<char>(strlen(pPassword) + 1);
        if (strlen(pPassword) == 0) {
            m_pPassword[0] = '\0';
        } else {
            strcpy(m_pPassword, pPassword);
        }
    }
    *m_ppCredentials = NULL;
    SetStep(Step(&JobBackEndServicesLogin::ValidateArguments, ""));
}

// 0x003B0C9C slot 0x00
// 0x003B0BB8 (deleting dtor)
nn::nex::JobBackEndServicesLogin::~JobBackEndServicesLogin()
{
    if (m_pConnectJob != NULL) {
        m_pConnectJob->ReleaseRef();
        m_pConnectJob = NULL;
    }
    if (m_pPassword != NULL) {
        MemoryManager::Free(reinterpret_cast<u32*>(m_pPassword) - 1);
    }
}

// 0x0072D108 | fefates:bytes-fuzzy [tier B]
nn::nex::StreamManager* nn::nex::JobBackEndServicesLogin::CreateStreamManager() const
{
    StreamManager* pStreamManager;
    if (m_pCreateStreamManager != NULL) {
        pStreamManager = m_pCreateStreamManager();
    } else {
        Network* pNetwork = Network::GetInstance();
        ClientStreamManager* pClientStreamManager =
            new ClientStreamManager(static_cast<Stream::Type>(SECURE_STREAM_TYPE), pNetwork != NULL ? pNetwork->m_pRootTransport : NULL);
        if (pClientStreamManager != NULL) {
            pClientStreamManager->m_pBroker = new ClientProtocolRequestBroker();
        }
        pStreamManager = pClientStreamManager;
    }
    if (!pStreamManager->Initialize(m_pBackEndServices->m_Port, m_pBackEndServices->m_StreamPort, m_pBackEndServices->m_StreamFlags)) {
        if (m_pCreateStreamManager == NULL) {
            pStreamManager->Terminate();
            delete pStreamManager;
        }
        return NULL;
    }
    SecureStream* pStream = new SecureStream();
    pStream->m_pStream = pStreamManager->m_pStream;
    pStreamManager->AssociateSecureStream(pStream, SecureStream::FilterIncomingConnection);
    return pStreamManager;
}

} // namespace nex
} // namespace nn
