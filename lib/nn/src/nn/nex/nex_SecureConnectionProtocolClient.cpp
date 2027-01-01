#include "nn/nex/nex_SecureConnectionProtocolClient.h"
#include "nn/nex/_Type_qBuffer/_Type_qBuffer_Api.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_ConnectionData.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00AE0724 (name is ours)
SecureConnectionProtocolClient::ProtoReturnFunction SecureConnectionProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

namespace {

// (inline) the connection data of the stations
inline void ExtractReturn(Message* pMessage, qList<ConnectionData>* pList)
{
    if (pList != NULL) {
        _Type_std_list<_DDL_ConnectionData>::Extract(pMessage, pList);
    } else {
        qList<ConnectionData> temporary[1];
        _Type_std_list<_DDL_ConnectionData>::Extract(pMessage, temporary);
    }
}
} // namespace

using namespace ClientProtocolCall;

// (inline) the start of a request: its key, the call of the context with its id and the method; false if the call is
// busy. Only CallRegister gets the original's registers from it (name is ours)
template <int METHOD>
static inline bool BeginRequest(Message* pMessage, u16 protocolId, ProtocolCallContext* pContext)
{
    AddRequestKey<METHOD>(pMessage, protocolId);
    if (!pContext->InitiateCall()) {
        return false;
    }
    pMessage->AppendPrimitive<u32>(pContext->m_Id);
    pMessage->AppendPrimitive<u32>(METHOD);
    return true;
}

// 0x003C3188
bool nn::nex::SecureConnectionProtocolClient::CallRegister(nn::nex::ProtocolCallContext* pContext, nn::nex::qResult* pResult, const nn::nex::qList<nn::nex::StationURL>& urls,
                                                           unsigned int* pConnectionId, nn::nex::StationURL* pPublicURL)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    if (!BeginRequest<METHOD_REGISTER>(pMessage, m_ProtocolId, pContext)) {
        lock.Leave();
        return false;
    }
    _Type_std_list<_Type_stationurl>::Add(pMessage, urls);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResult);
        pContext->AddReturnValuePtr(pConnectionId);
        pContext->AddReturnValuePtr(pPublicURL);
    }
    s_ProtoReturnFunctions[METHOD_REGISTER - 1] = ProtoReturn_Register;
    if (m_IsEndPointKept && (m_Flags & FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C3318
bool nn::nex::SecureConnectionProtocolClient::CallRegisterEx(nn::nex::ProtocolCallContext* pContext, nn::nex::qResult* pResult,
                                                             const nn::nex::qList<nn::nex::StationURL>& urls, unsigned int* pConnectionId, nn::nex::StationURL* pPublicURL,
                                                             const nn::nex::AnyObjectHolder<nn::nex::Data, nn::nex::String>& data)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    AddRequestKey<METHOD_REGISTER_EX>(pMessage, m_ProtocolId);
    if (!pContext->InitiateCall()) {
        lock.Leave();
        return false;
    }
    pMessage->AppendPrimitive<u32>(pContext->m_Id);
    pMessage->AppendPrimitive<u32>(METHOD_REGISTER_EX);
    _Type_std_list<_Type_stationurl>::Add(pMessage, urls);
    data.StreamIn(pMessage);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pResult);
        pContext->AddReturnValuePtr(pConnectionId);
        pContext->AddReturnValuePtr(pPublicURL);
    }
    s_ProtoReturnFunctions[METHOD_REGISTER_EX - 1] = ProtoReturn_RegisterEx;
    if (m_IsEndPointKept && (m_Flags & FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C34CC
bool nn::nex::SecureConnectionProtocolClient::CallReplaceURL(nn::nex::ProtocolCallContext* pContext, const nn::nex::StationURL& target, const nn::nex::StationURL& url)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    AddRequestKey<METHOD_REPLACE_URL>(pMessage, m_ProtocolId);
    if (!pContext->InitiateCall()) {
        lock.Leave();
        return false;
    }
    pMessage->AppendPrimitive<u32>(pContext->m_Id);
    pMessage->AppendPrimitive<u32>(METHOD_REPLACE_URL);
    _Type_stationurl::Add(pMessage, target);
    _Type_stationurl::Add(pMessage, url);
    s_ProtoReturnFunctions[METHOD_REPLACE_URL - 1] = ProtoReturn_ReplaceURL;
    if (m_IsEndPointKept && (m_Flags & FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C3638
bool nn::nex::SecureConnectionProtocolClient::CallSendReport(nn::nex::ProtocolCallContext* pContext, const unsigned int& reportId, const nn::nex::qBuffer& data)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    AddRequestKey<METHOD_SEND_REPORT>(pMessage, m_ProtocolId);
    if (!pContext->InitiateCall()) {
        lock.Leave();
        return false;
    }
    pMessage->AppendPrimitive<u32>(pContext->m_Id);
    pMessage->AppendPrimitive<u32>(METHOD_SEND_REPORT);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&reportId), sizeof(reportId));
    _Type_qBuffer::Add(pMessage, data);
    s_ProtoReturnFunctions[METHOD_SEND_REPORT - 1] = ProtoReturn_SendReport;
    if (m_IsEndPointKept && (m_Flags & FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C37A8
void nn::nex::SecureConnectionProtocolClient::ProtoReturn_Register(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn(pMessage, static_cast<qResult*>(pContext->m_ReturnValues[0]));
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn(pMessage, static_cast<u32*>(pContext->m_ReturnValues[1]));
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn(pMessage, static_cast<StationURL*>(pContext->m_ReturnValues[2]));
}

// 0x003C3914
void nn::nex::SecureConnectionProtocolClient::ProtoReturn_RegisterEx(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn(pMessage, static_cast<qResult*>(pContext->m_ReturnValues[0]));
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn(pMessage, static_cast<u32*>(pContext->m_ReturnValues[1]));
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn(pMessage, static_cast<StationURL*>(pContext->m_ReturnValues[2]));
}

// 0x003C3A80
void nn::nex::SecureConnectionProtocolClient::ProtoReturn_ReplaceURL(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003C3A84
void nn::nex::SecureConnectionProtocolClient::ProtoReturn_SendReport(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do: the method has no results
}

// 0x003C3A88
bool nn::nex::SecureConnectionProtocolClient::CallRequestConnectionData(nn::nex::ProtocolCallContext* pContext, bool* pIsSuccess, const unsigned int& connectionId,
                                                                        const unsigned int& principalId, nn::nex::qList<nn::nex::ConnectionData>* pConnectionData)
{
    Message message;
    CallLock lock(GetLock());
    Message* pMessage = &message;
    AddRequestKey<METHOD_REQUEST_CONNECTION_DATA>(pMessage, m_ProtocolId);
    if (!pContext->InitiateCall()) {
        lock.Leave();
        return false;
    }
    pMessage->AppendPrimitive<u32>(pContext->m_Id);
    pMessage->AppendPrimitive<u32>(METHOD_REQUEST_CONNECTION_DATA);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&connectionId), sizeof(connectionId));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&principalId), sizeof(principalId));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pIsSuccess);
        pContext->AddReturnValuePtr(pConnectionData);
    }
    s_ProtoReturnFunctions[METHOD_REQUEST_CONNECTION_DATA - 1] = ProtoReturn_RequestConnectionData;
    if (m_IsEndPointKept && (m_Flags & FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C3C20 slot 0x50 | fefates:bytes
void nn::nex::SecureConnectionProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    u32 methodId;
    pMessage->ExtractPrimitive(&methodId);
    methodId &= 0x7FFF;
    if (methodId == 0 || methodId > METHOD_COUNT) {
        SetCallError(qResult(RESULT_NOT_IMPLEMENTED));
        return;
    }
    ProtoReturnFunction pFunction = s_ProtoReturnFunctions[methodId - 1];
    if (pFunction != NULL) {
        pFunction(pMessage, pContext);
    }
}

// 0x003C3CAC | fefates:bytes [tier B]
void nn::nex::SecureConnectionProtocolClient::ProtoReturn_RequestConnectionData(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn(pMessage, static_cast<bool*>(pContext->m_ReturnValues[0]));
    if (pMessage->m_IsError) {
        return;
    }
    ExtractReturn(pMessage, static_cast<qList<ConnectionData>*>(pContext->m_ReturnValues[1]));
}

// 0x003C42BC
nn::nex::SecureConnectionProtocolClient::SecureConnectionProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        SecureConnectionProtocolClient* pResponder = new SecureConnectionProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn
