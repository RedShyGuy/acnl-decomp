#include "nn/nex/nex_UtilityProtocolClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00ADDB24 (name is ours)
UtilityProtocolClient::ProtoReturnFunction UtilityProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

namespace {
typedef _Type_map<_Type_uint16, _Type_uint32> SettingsType;
} // namespace

using namespace ClientProtocolCall;

// 0x0039AE48 (name is ours)
bool nn::nex::UtilityProtocolClient::CallGetIntegerSettings(nn::nex::ProtocolCallContext* pContext, const unsigned int& index, nn::nex::qMap<u16, u32>* pSettings)
{
    Message message;
    CriticalSection& lock = GetSchedulerLock();
    if (!BeginRegistered(this, &message, lock, pContext, METHOD_GET_INTEGER_SETTINGS)) {
        return false;
    }
    message.AppendRaw(reinterpret_cast<const u8*>(&index), sizeof(index));
    if (pContext != NULL) {
        pContext->AddReturnValuePtr(pSettings);
    }
    s_ProtoReturnFunctions[METHOD_GET_INTEGER_SETTINGS - 1] = ProtoReturn_GetIntegerSettings;
    return EndRegistered(this, &message, lock, pContext);
}

// 0x0039AFA4 slot 0x50
void nn::nex::UtilityProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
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

// 0x0039B028 (name is ours)
void nn::nex::UtilityProtocolClient::ProtoReturn_GetIntegerSettings(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    qMap<u16, u32>* pSettings = static_cast<qMap<u16, u32>*>(pContext->GetReturnValuePtr(0));
    if (pSettings != NULL) {
        SettingsType::Extract(pMessage, pSettings);
    } else {
        qMap<u16, u32> temporary[1];
        SettingsType::Extract(pMessage, temporary);
    }
}

// 0x0039B574
nn::nex::UtilityProtocolClient::UtilityProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        UtilityProtocolClient* pResponder = new UtilityProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn

