#include "nn/nex/nex_NATTraversalReportInternalProtocolClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00AE6BBC (name is ours)
NATTraversalReportInternalProtocolClient::ProtoReturnFunction NATTraversalReportInternalProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

using namespace ClientProtocolCall;

// 0x003CD070 slot 0x50
void nn::nex::NATTraversalReportInternalProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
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

// 0x003CD0F4
nn::nex::NATTraversalReportInternalProtocolClient::NATTraversalReportInternalProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        NATTraversalReportInternalProtocolClient* pResponder = new NATTraversalReportInternalProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

} // namespace nex
} // namespace nn
