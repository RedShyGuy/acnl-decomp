#include "nn/nex/nex_MessageDeliveryProtocolClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_AnyDataAdapter.h"
#include "nn/nex/nex_Data.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x0096B12C (name is ours)
MessageDeliveryProtocolClient::ProtoReturnFunction MessageDeliveryProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

using namespace ClientProtocolCall;

// 0x003C0F0C
bool nn::nex::MessageDeliveryProtocolClient::CallDeliverMessage(nn::nex::ProtocolCallContext* pContext, const nn::nex::AnyObjectHolder<nn::nex::Data, nn::nex::String>& oUserMessage)
{
    Message message;
    CallLock lock(GetSchedulerLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_DELIVER_MESSAGE);
    oUserMessage.StreamIn(pMessage);
    s_ProtoReturnFunctions[METHOD_DELIVER_MESSAGE - 1] = ProtoReturn_DeliverMessage;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003C10E0
void nn::nex::MessageDeliveryProtocolClient::ProtoReturn_DeliverMessage(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003C105C slot 0x50
void nn::nex::MessageDeliveryProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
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

// 0x003C10E4
nn::nex::MessageDeliveryProtocolClient::MessageDeliveryProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        MessageDeliveryProtocolClient* pResponder = new MessageDeliveryProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn
