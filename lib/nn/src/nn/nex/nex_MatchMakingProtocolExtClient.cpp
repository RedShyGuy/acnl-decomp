#include "nn/nex/nex_MatchMakingProtocolExtClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00AE6AFC (name is ours)
MatchMakingProtocolExtClient::ProtoReturnFunction MatchMakingProtocolExtClient::s_ProtoReturnFunctions[METHOD_COUNT];

using namespace ClientProtocolCall;

// 0x003BDAC8 | fefates
bool nn::nex::MatchMakingProtocolExtClient::CallEndParticipation(nn::nex::ProtocolCallContext* pContext, bool* pRetval, const unsigned int& idGathering, const nn::nex::String& strMessage)
{
    Message message;
    CallLock lock(GetSchedulerLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_END_PARTICIPATION);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&idGathering), sizeof(idGathering));
    _Type_string::Add(pMessage, strMessage);
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pRetval);
    }
    s_ProtoReturnFunctions[METHOD_END_PARTICIPATION - 1] = ProtoReturn_EndParticipation;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003BDCB8 (name is ours)
void nn::nex::MatchMakingProtocolExtClient::ProtoReturn_EndParticipation(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    ExtractReturn(pMessage, static_cast<bool*>(pContext->GetReturnValuePtr(0)));
}

// 0x003BDC34 slot 0x50
void nn::nex::MatchMakingProtocolExtClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    u32 methodId = ExtractMethodID(pMessage) & 0x7FFF;
    if (methodId == 0 || methodId > METHOD_COUNT) {
        SetCallError(qResult(RESULT_NOT_IMPLEMENTED));
        return;
    }
    ProtoReturnFunction pFunction = s_ProtoReturnFunctions[methodId - 1];
    if (pFunction != NULL) {
        pFunction(pMessage, pContext);
    }
}

// 0x003BDCE4
nn::nex::MatchMakingProtocolExtClient::MatchMakingProtocolExtClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        MatchMakingProtocolExtClient* pResponder = new MatchMakingProtocolExtClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn
