#include "nn/nex/nex_ConnectivityManager.h"
#include "nn/nex/nex_CallContext.h"
#include "nn/nex/nex_CallContextRegister.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_InstanceTable.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_PacketBufferManager.h"
#include "nn/nex/nex_Relay.h"
#include "nn/nex/nex_RootTransport.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_StationURL.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {

// (inline in the constructor of Network)
nn::nex::ConnectivityManager::ConnectivityManager()
    : PseudoSingleton(KIND), m_Unknown0x11(0), m_Unknown0x12(1), m_PortNumber(RootTransport::GetWellKnownPortNumber()), m_Unknown0x16(0), m_Unknown0x18(0),
      m_CallContextId(0), m_Unknown0x20(0), m_Unknown0x24(0), m_HasPacketBuffer(false)
{
}

// 0x00392B78 | fefates:callgraph [tier C]
void nn::nex::ConnectivityManager::SetRelayPublicAddress()
{
    qList<StationURL> urls;
    Network::GetInstance()->GetStationURLs(urls);
    for (qList<StationURL>::iterator it = urls.begin(); it != urls.end(); ++it) {
        if (!(it->GetParamValue(StationURL::KEY_TYPE, 0) & StationURL::TYPE_PUBLIC)) {
            continue;
        }
        if (it->GetParamValue(StationURL::KEY_RV_CONNECTION_ID, 0) == 0) {
            continue;
        }
        Relay* pRelay = RootTransport::GetInstance()->GetRelay();
        it->ValidateData();
        pRelay->m_Address.m_SockAddr = it->m_pAddress->m_SockAddr;
    }
}

// 0x00392CAC slot 0x00
// 0x00392C7C (deleting dtor)
nn::nex::ConnectivityManager::~ConnectivityManager()
{
    if (m_CallContextId != 0) {
        Core* pCore = Core::GetInstance();
        ScopedCS lock((pCore != NULL ? pCore->m_pScheduler : NULL)->m_Lock);
        CallContext* pContext = Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_CallContextId);
        if (pContext != NULL && pContext->m_State == CallContext::STATE_CALL_IN_PROGRESS) {
            pContext->SetStateImpl(CallContext::STATE_FAILURE, qResult(RESULT_CANCELLED), true);
        }
    }
    if (m_HasPacketBuffer) {
        PacketBufferManager* pManager = PacketBufferManager::GetInstance();
        ScopedCS lock(PacketBufferManager::s_Lock);
        pManager->m_Unknown0x24--;
        m_HasPacketBuffer = false;
    }
}

} // namespace nex
} // namespace nn
