#include "nn/pia/inet/inet_NatProbeList.h"
#include "nn/pia/common/common_NewArray.h"
#include "nn/pia/common/common_Result.h"
#include "nn/pia/common/common_TimeSpan.h"
#include "nn/pia/transport/transport_StationLocation.h"

namespace nn {
namespace pia {
namespace inet {
namespace {
const u64 TRACE_FLAG = 0x8000ULL;
} // namespace

// 0x0097FA14
nn::pia::inet::NatProbeSetting g_NatProbeSetting = {50, 90000};

// 0x003E4554 | fefates:bytes [tier B]
bool nn::pia::inet::NatProbeList::ProcessProbe(const nn::pia::transport::StationLocation& location, unsigned char kind)
{
    common::Time now;
    now.SetNow();
    NatProbe* pProbe = FindByConnectionId(location.m_StationKey);
    if (pProbe != NULL) {
        bool isUpdated = pProbe->UpdateTargetAddress(location);
        removeDifferentConnectionIdAndSameAddressPortProbes(pProbe->m_Location);
        pProbe->m_UpdateTime = now;
        removeNotReceivedProbes(location.m_StationKey);
        return isUpdated;
    }
    location.Trace(TRACE_FLAG);
    common::TimeSpan timeout(common::TimeSpan::GetTicksPerMSec().GetTick() * g_NatProbeSetting.m_TimeoutMSec);
    NatProbe probe(location, now, timeout, kind, g_NatProbeSetting.m_SprayCountMax, 0);
    return AddProbe(probe);
}

// 0x003E4698 | fefates:bytes [tier B]
void nn::pia::inet::NatProbeList::ProcessProbeReply(const nn::pia::transport::StationLocation& location, nn::pia::common::Time sendTime, unsigned char kind)
{
    NatProbe* pProbe = FindByAddressAndConnectionId(location);
    if (pProbe == NULL) {
        location.Trace(TRACE_FLAG);
        return;
    }
    pProbe->UpdateTargetPort(location);
    removeDifferentConnectionIdAndSameAddressPortProbes(pProbe->m_Location);
    common::Time now;
    now.SetNow();
    if (sendTime.m_Tick != 0) {
        pProbe->UpdateRtt(now, sendTime);
    }
    pProbe->m_UpdateTime = now;
    pProbe->m_Kind = kind;
    removeNotReceivedProbes(location.m_StationKey);
}

// 0x003E4794 | fefates:bytes [tier B]
nn::pia::inet::NatProbe* nn::pia::inet::NatProbeList::FindByConnectionId(unsigned int connectionId)
{
    for (Iterator it = Begin(); it != End(); ++it) {
        if (it->m_Location.m_StationKey == connectionId) {
            return &*it;
        }
    }
    return NULL;
}

// 0x003E47C4 | fefates:bytes [tier B]
void nn::pia::inet::NatProbeList::removeNotReceivedProbes(unsigned int connectionId)
{
    for (Iterator it = Begin(); it != End();) {
        NatProbe* pProbe = &*it;
        if (pProbe->m_UpdateTime.m_Tick == 0 && pProbe->m_Location.m_StationKey == connectionId) {
            ++it;
            RemoveProbe(pProbe);
        } else {
            ++it;
        }
    }
}

// 0x003E4868 | fefates:bytes [tier B]
bool nn::pia::inet::NatProbeList::RemoveProbesByConnectionId(unsigned int connectionId)
{
    bool isRemoved = false;
    for (Iterator it = Begin(); it != End();) {
        NatProbe* pProbe = &*it;
        ++it;
        if (pProbe->m_Location.m_StationKey == connectionId) {
            RemoveProbe(pProbe);
            isRemoved = true;
        }
    }
    return isRemoved;
}

// 0x003E4900 | fefates:bytes [tier B]
nn::pia::inet::NatProbe* nn::pia::inet::NatProbeList::FindByAddressAndConnectionId(const nn::pia::transport::StationLocation& location)
{
    for (Iterator it = Begin(); it != End(); ++it) {
        if (it->m_Location.m_StationAddress.m_InetAddress.m_Address == location.m_StationAddress.m_InetAddress.m_Address &&
            it->m_Location.m_StationKey == location.m_StationKey) {
            return &*it;
        }
    }
    return NULL;
}

// 0x003E4958 | fefates:bytes [tier B]
nn::pia::inet::NatProbe* nn::pia::inet::NatProbeList::FindByAddressPortAndConnectionId(const nn::pia::transport::StationLocation& location)
{
    for (Iterator it = Begin(); it != End(); ++it) {
        if (it->m_Location.m_StationAddress.m_InetAddress.GetKey() == location.m_StationAddress.m_InetAddress.GetKey() &&
            it->m_Location.m_StationKey == location.m_StationKey) {
            return &*it;
        }
    }
    return NULL;
}

// 0x003E49CC | fefates:bytes [tier B]
bool nn::pia::inet::NatProbeList::RemoveSameAddressPortAndConnectionIdProbes(const nn::pia::transport::StationLocation& location)
{
    bool isRemoved = false;
    for (Iterator it = Begin(); it != End();) {
        NatProbe* pProbe = &*it;
        if (pProbe->m_Location.m_StationAddress.m_InetAddress.GetKey() == location.m_StationAddress.m_InetAddress.GetKey() &&
            pProbe->m_Location.m_StationKey == location.m_StationKey) {
            ++it;
            RemoveProbe(pProbe);
            isRemoved = true;
        } else {
            ++it;
        }
    }
    return isRemoved;
}

// 0x003E4AA0 | fefates:bytes [tier B]
void nn::pia::inet::NatProbeList::removeDifferentConnectionIdAndSameAddressPortProbes(const nn::pia::transport::StationLocation& location)
{
    for (Iterator it = Begin(); it != End();) {
        NatProbe* pProbe = &*it;
        if (pProbe->m_Location.m_StationKey != location.m_StationKey &&
            pProbe->m_Location.m_StationAddress.m_InetAddress.GetKey() == location.m_StationAddress.m_InetAddress.GetKey()) {
            ++it;
            RemoveProbe(pProbe);
        } else {
            ++it;
        }
    }
}

// 0x003E4B68 | fefates:bytes [tier B]
void nn::pia::inet::NatProbeList::removeDifferentPortAndSameAddressAndConnectionIdProbes(const nn::pia::transport::StationLocation& location)
{
    for (Iterator it = Begin(); it != End();) {
        NatProbe* pProbe = &*it;
        if (pProbe->m_Location.m_StationAddress.m_InetAddress.m_Address == location.m_StationAddress.m_InetAddress.m_Address &&
            pProbe->m_Location.m_StationKey == location.m_StationKey) {
            ++it;
            RemoveProbe(pProbe);
        } else {
            ++it;
        }
    }
}

// 0x003E4C14 | fefates:bytes [tier B]
bool nn::pia::inet::NatProbeList::AddProbe(const nn::pia::inet::NatProbe& probe)
{
    probe.Trace(TRACE_FLAG);
    if (probe.m_UpdateTime.m_Tick != 0) {
        removeNotReceivedProbes(probe.m_Location.m_StationKey);
        removeDifferentConnectionIdAndSameAddressPortProbes(probe.m_Location);
    } else {
        removeDifferentPortAndSameAddressAndConnectionIdProbes(probe.m_Location);
        removeDifferentConnectionIdAndSameAddressPortProbes(probe.m_Location);
    }
    NatProbe* pProbe;
    if (probe.m_Unknown0x40) {
        pProbe = PushFrontNew();
    } else {
        pProbe = PushBackNew();
    }
    if (pProbe == NULL) {
        return false;
    }
    *pProbe = probe;
    return true;
}

// 0x003E4E80 | fefates:bytes [tier B]
nn::pia::inet::NatProbeList::NatProbeList() : m_pNodeBuffer(NULL)
{
    m_pNodeBuffer = common::NewArray<u8>(PROBE_NUM_MAX * sizeof(Node));
    if (m_pNodeBuffer != NULL) {
        Initialize(reinterpret_cast<Node*>(m_pNodeBuffer), PROBE_NUM_MAX);
    }
    Clear();
}

// 0x003E5070 | fefates:callgraph
// 0x003E4FB8 (deleting dtor)
nn::pia::inet::NatProbeList::~NatProbeList()
{
    if (!common::IsValidPointer(m_pNodeBuffer)) {
        return;
    }
    Clear();
    if (m_pNodeBuffer != NULL) {
        common::DeleteArray(m_pNodeBuffer);
    }
    m_pNodeBuffer = NULL;
}

} // namespace inet
} // namespace pia
} // namespace nn
