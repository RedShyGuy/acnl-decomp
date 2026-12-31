#include "nn/nex/nex_NATTraversalProtocolClient.h"
#include "nn/nex/nex_ClientProtocolCall.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRegistry.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/_Type_stationurl/_Type_stationurl_Api.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_StationURL.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x00AE6B9C (name is ours)
NATTraversalProtocolClient::ProtoReturnFunction NATTraversalProtocolClient::s_ProtoReturnFunctions[METHOD_COUNT];

using namespace ClientProtocolCall;

// 0x003BA1A0 (name is ours)
bool nn::nex::NATTraversalProtocolClient::CallReportNATProperties(nn::nex::ProtocolCallContext* pContext, const unsigned int& mapping, const unsigned int& filtering, const unsigned int& rtt)
{
    Message message;
    CallLock lock(GetSchedulerLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_REPORT_NAT_PROPERTIES);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&mapping), sizeof(mapping));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&filtering), sizeof(filtering));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&rtt), sizeof(rtt));
    s_ProtoReturnFunctions[METHOD_REPORT_NAT_PROPERTIES - 1] = ProtoReturn_ReportNATProperties;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003BA38C (name is ours)
bool nn::nex::NATTraversalProtocolClient::CallReportNATTraversalResult(nn::nex::ProtocolCallContext* pContext, const unsigned int& cid, const bool& isSucceeded, const unsigned int& rtt)
{
    Message message;
    CallLock lock(GetSchedulerLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_REPORT_NAT_TRAVERSAL_RESULT);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&cid), sizeof(cid));
    *pMessage << isSucceeded;
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&rtt), sizeof(rtt));
    s_ProtoReturnFunctions[METHOD_REPORT_NAT_TRAVERSAL_RESULT - 1] = ProtoReturn_ReportNATTraversalResult;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003BA4FC (name is ours)
bool nn::nex::NATTraversalProtocolClient::CallRequestProbeInitiationExt(nn::nex::ProtocolCallContext* pContext, const nn::nex::qList<nn::nex::StationURL>& targets, const nn::nex::StationURL& source)
{
    Message message;
    CallLock lock(GetSchedulerLock());
    Message* pMessage = &message;
    ProtocolRequestBroker::InitMessage(pMessage, m_ProtocolId, static_cast<Protocol::_Type>(Protocol::COMMAND_REQUEST));
    if (!RegisterCallContext(pMessage, pContext)) {
        lock.Leave();
        return false;
    }
    AddMethodID(pMessage, METHOD_REQUEST_PROBE_INITIATION_EXT);
    _Type_qlist<_Type_stationurl>::Add(pMessage, targets);
    _Type_stationurl::Add(pMessage, source);
    s_ProtoReturnFunctions[METHOD_REQUEST_PROBE_INITIATION_EXT - 1] = ProtoReturn_RequestProbeInitiationExt;
    if (m_IsEndPointKept && FlagIsSet(FLAG_SEND_UNLOCKED)) {
        lock.Leave();
        return SendRequest(pContext, &message);
    }
    bool result = SendRequest(pContext, &message);
    lock.Leave();
    return result;
}

// 0x003BA680 (name is ours)
void nn::nex::NATTraversalProtocolClient::ProtoReturn_ReportNATProperties(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003BA684 (name is ours)
void nn::nex::NATTraversalProtocolClient::ProtoReturn_ReportNATTraversalResult(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003BA688 (name is ours)
void nn::nex::NATTraversalProtocolClient::ProtoReturn_RequestProbeInitiationExt(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
{
    // nothing to do
}

// 0x003BA308 slot 0x50
void nn::nex::NATTraversalProtocolClient::ExtractCallSpecificResults(nn::nex::Message* pMessage, nn::nex::ProtocolCallContext* pContext)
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

// 0x003BA68C
nn::nex::NATTraversalProtocolClient::NATTraversalProtocolClient(unsigned short id) : ClientProtocol(FLAG_REGISTER)
{
    if (id != 0) {
        m_ProtocolId = id;
        NATTraversalProtocolClient* pResponder = new NATTraversalProtocolClient(0);
        RVClientCore::GetInstance()->m_pProtocolRegistry->RegisterProtocol(id, pResponder);
    }
}

// 0x003BA784 slot 0x00
// 0x003BA774 (deleting dtor)
nn::nex::NATTraversalProtocolClient::~NATTraversalProtocolClient()
{
    // nothing to do
}

} // namespace nex
} // namespace nn
