#include "nn/nex/nex_JobDataStoreFileServer.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_RootCaReader.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_ResultCodes.h"
#include "nn/nex/nex_HttpStatus.h"

namespace nn {
namespace nex {
// 0x0095F620 (name is ours)
const char* JobDataStoreFileServer::s_RootCaNames[ROOT_CA_COUNT] = {"CACERT_PUBLIC_CA_5.der", "CACERT_PUBLIC_CA_6.der", "CACERT_PUBLIC_CA_7.der",
                                                                    "CACERT_PUBLIC_CA_8.der"};

namespace {
// the largest error body that is kept
const u32 MAX_ERROR_BODY_SIZE = 10240;
const u32 MAX_RETRY_COUNT = 3;

} // namespace

// 0x0039C4D4 slot 0x34 | fefates:callseq
nn::nex::qResult nn::nex::JobDataStoreFileServer::Initialize(unsigned int callContextId, const nn::nex::String& url, nn::nex::HttpConnection::Method method,
                                                            nn::nex::HttpEventListener* pListener, unsigned int chunkSize)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    m_CallContextId = callContextId;
    m_URL = url;
    m_Method = method;
    m_pListener = pListener;
    m_ChunkSize = chunkSize;
    RootCaReader* pReader = new RootCaReader();
    bool isRead = pReader->Read(m_RootCas, s_RootCaNames, ROOT_CA_COUNT);
    delete pReader;
    if (!isRead) {
        return qResult(RESULT_NO_ROOT_CA);
    }
    SetStep(Step(&JobDataStoreFileServer::StepHttp, ""));
    bool isSuccess = true;
    return qResult(isSuccess);
}

// 0x0039C638 | fefates:bytes [tier B]
void nn::nex::JobDataStoreFileServer::CompleteJob(const nn::nex::qResult& result)
{
    CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
    if (pContext != NULL) {
        if (result) {
            pContext->SignalSuccess(result);
        } else {
            pContext->SignalFailure(result);
        }
    } else {
        m_CallContext.Cancel(CallContext::STATE_CANCELLED);
    }
    SetToComplete();
}

// 0x0039C6B8 | fefates:bytes [tier B]
// 0x00772274 (thunk 104)
void nn::nex::JobDataStoreFileServer::PrepareRequest(nn::nex::HttpConnection* pConnection)
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    for (u32 i = 0; i < ROOT_CA_COUNT; i++) {
        if (!pConnection->AddRootCa(m_RootCas[i].begin(), m_RootCas[i].size())) {
            CompleteJob(qResult(RESULT_FAILURE));
            return;
        }
    }
    // only the root CAs of the file server
    pConnection->m_UsesRootCas = false;
    pConnection->m_UsesClientCert = false;
    m_pListener->PrepareRequest(pConnection);
}

// 0x0039C79C slot 0x44
// 0x00772358 (thunk)
bool nn::nex::JobDataStoreFileServer::ProcessResponse(const unsigned char* pData, unsigned int size)
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return false;
    }
    if (IsHttpSuccess(m_StatusCode)) {
        if (m_Method == HttpConnection::METHOD_POST) {
            return true;
        }
        return m_pListener->ProcessResponse(pData, size);
    }
    // the body of an error is kept
    if (m_ErrorBody.size() + size > MAX_ERROR_BODY_SIZE) {
        m_IsTooLarge = true;
        m_CallContext.Cancel(CallContext::STATE_CANCELLED);
    } else {
        m_ErrorBody.insert(m_ErrorBody.end(), pData, pData + size);
    }
    return true;
}

// 0x0039C88C slot 0x3C
// 0x00772448 (thunk)
unsigned int nn::nex::JobDataStoreFileServer::PostChunkedBuffer(nn::nex::HttpConnection* pConnection, unsigned char* pBuffer, unsigned int size, bool* pIsLast)
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return 0;
    }
    return m_pListener->PostChunkedBuffer(pConnection, pBuffer, size, pIsLast);
}

// 0x0039C924 | fefates:bytes [tier B]
void nn::nex::JobDataStoreFileServer::StepWaitingForHttp()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    if (m_CallContext.m_State != CallContext::STATE_SUCCESS) {
        // (a message was logged: "HTTP Connection failure 0x%x")
        CompleteJob(m_CallContext.m_Result);
        return;
    }
    if (IsHttpSuccess(m_StatusCode)) {
        CompleteJob(qResult(RESULT_SUCCESS));
        return;
    }
    m_ErrorBody.push_back(0);
    if (m_IsTooLarge) {
        CompleteJob(qResult(RESULT_HTTP_ERROR));
        return;
    }
    switch (m_StatusCode) {
        case HTTP_STATUS_TEMPORARY_REDIRECT:
            if (String::IsEqual(m_Location.m_pString, L"") || m_RedirectCount >= HTTP_MAX_REDIRECT_COUNT) {
                CompleteJob(qResult(RESULT_HTTP_ERROR));
                return;
            }
            m_URL = m_Location;
            SetStep(Step(&JobDataStoreFileServer::StepHttp, ""));
            return;
        case HTTP_STATUS_NOT_FOUND:
            CompleteJob(qResult(RESULT_NOT_FOUND));
            return;
        case HTTP_STATUS_CONFLICT:
        case HTTP_STATUS_INTERNAL_SERVER_ERROR:
            if (m_RedirectCount >= MAX_RETRY_COUNT) {
                CompleteJob(qResult(RESULT_TOO_MANY_RETRIES));
                return;
            }
            SetStep(Step(&JobDataStoreFileServer::StepHttp, ""));
            return;
        default:
            CompleteJob(qResult(RESULT_HTTP_ERROR));
            return;
    }
}

// 0x0039CC00 slot 0x40
// 0x007724E0 (thunk)
void nn::nex::JobDataStoreFileServer::ProcessResponseHeader(nn::nex::HttpConnection* pConnection, int statusCode)
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    m_StatusCode = statusCode;
    if (statusCode == HTTP_STATUS_TEMPORARY_REDIRECT) {
        pConnection->GetHeaderField("Location", &m_Location);
    }
    if (IsHttpSuccess(m_StatusCode)) {
        m_pListener->ProcessResponseHeader(pConnection, statusCode);
    }
}

// 0x0039CCBC | fefates:bytes [tier B]
void nn::nex::JobDataStoreFileServer::StepHttp()
{
    if (Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId) == NULL) {
        CompleteJob(qResult(RESULT_CANCELLED));
        return;
    }
    m_StatusCode = 0;
    m_ErrorBody.clear();
    m_IsTooLarge = false;
    m_Location = L"";
    m_RedirectCount++;
    m_CallContext.Reset();
    qResult result = m_HttpClient.Start(&m_CallContext, m_URL, static_cast<HttpConnection::Method>(m_Method), this, m_ChunkSize);
    if (!result) {
        CompleteJob(qResult(RESULT_CALL_FAILED));
        return;
    }
    // the request is cancelled with the call of the caller
    Core::GetInstance()->GetCallContextRegister()->AssociateCallContext(m_CallContextId, m_CallContext.m_Id);
    SetToSuspended();
    ResumeOnCallCompletion(&m_CallContext, new Step(&JobDataStoreFileServer::StepWaitingForHttp, ""));
}

// 0x0039CEB0 slot 0x00
// 0x0039CE40 (deleting dtor)
// 0x00772608 (thunk)
// 0x0077259C (deleting thunk)
nn::nex::JobDataStoreFileServer::~JobDataStoreFileServer()
{
    // nothing to do
}

} // namespace nex
} // namespace nn
