#include "nn/nex/nex_StationProbe.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_CriticalSection.h"
#include "nn/nex/nex_NATTraversalEngine.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_Scheduler.h"

namespace nn {
namespace nex {

// 0x00360F58 | fefates:bytes [tier B]
void nn::nex::StationProbe::Reset()
{
    m_URL.Copy(StationURL(L""));
    m_RoundTripTime = static_cast<u32>(-1);
}

// 0x00360F9C (name is ours)
void nn::nex::StationProbe::Update()
{
    NATTraversalEngine* pEngine = Network::GetInstance()->m_pNATTraversalEngine;
    bool isFinished = true;
    for (qList<StationURL>::iterator it = m_URLs.begin(); it != m_URLs.end(); ++it) {
        const StationURL& url = *it;
        u32 roundTripTime;
        {
            ScopedCS lock(Scheduler::GetInstance()->m_Lock);
            URLProbe* pProbe = pEngine->m_FinishedProbes.FindProbe(url);
            roundTripTime = pProbe != NULL ? pProbe->m_Result : static_cast<u32>(-1);
        }
        if (roundTripTime != static_cast<u32>(-1) && roundTripTime < m_RoundTripTime) {
            m_RoundTripTime = roundTripTime;
            // (the URL as updated by the probe)
            ScopedCS lock(Scheduler::GetInstance()->m_Lock);
            URLProbe* pProbe = pEngine->m_FinishedProbes.FindProbe(url);
            if (pProbe != NULL && pProbe->m_URL != url) {
                m_URL.Copy(pProbe->m_URL);
            } else {
                m_URL.Copy(url);
            }
        }
        if (!pEngine->IsProbeFailed(url)) {
            isFinished = false;
        }
    }
    if (isFinished) {
        m_IsFinished = true;
    }
}

} // namespace nex
} // namespace nn
