#include "nn/nex/nex_NATTraversalEngine.h"
#include "byteswap.h"
#include "nn/nex/nex_Buffer.h"
#include "nn/nex/nex_ByteStream.h"
#include "nn/nex/nex_ConnectivityManager.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_CriticalSection.h"
#include "nn/nex/nex_InetAddress.h"
#include "nn/nex/nex_JobCheckAndRelay.h"
#include "nn/nex/nex_NATProperties.h"
#include "nn/nex/nex_NATRelayInterface.h"
#include "nn/nex/nex_NATTraversalStream.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_Relay.h"
#include "nn/nex/nex_RelayStream.h"
#include "nn/nex/nex_RootTransport.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_StringStream.h"

namespace nn {
namespace nex {

// the time to live of the "Dummy" packets and of the first probes of a probe request (names are
// ours, like the ones below)
// 0x0096C932
u8 NATTraversalEngine::s_DummyPacketTTL = 3;
// the port of the NAT check server
// 0x0096C940
u16 NATTraversalEngine::s_NATCheckPort = 33335;
// the time of a probe (ms)
// 0x0096CA0C
s32 NATTraversalEngine::s_ProbeTimeout = 60000;
// the time between the updates of DoWork (ms)
// 0x0096CA10
s32 NATTraversalEngine::s_UpdateInterval = 500;
// the probes to public URLs at the same time
// 0x0096CA18
u32 NATTraversalEngine::s_MaxProbeCount = 32;
// the time between the keep-alives of the NAT check server (ms)
// 0x0096CA1C
s32 NATTraversalEngine::s_ServerKeepAliveInterval = 10000;
// the time the peer has for the probes of a probe request (ms)
// 0x0096CA20
s32 NATTraversalEngine::s_ProbeRequestTimeout = 10000;
// the "Dummy" packets that are sent at once
// 0x0096CA24
u32 NATTraversalEngine::s_DummyPacketCount = 5;
// 0x0096CA14 (name is ours)
s32 NATTraversalEngine::s_Unknown0x96CA14 = 60000;

// (the original has more statics that only functions use that the linker removed; name is ours)
void nn::nex::NATTraversalEngine::ResetUnknownStatics()
{
    s_Unknown0x96CA14 = 60000;
}

namespace {
// the types of the probes
const u8 PROBE_TYPE_REQUEST = 0;
const u8 PROBE_TYPE_REPLY = 1;
// the time between the probes after a reply (ms) and the probes without a reply
const int PROBE_INTERVAL = 90000;
const u32 MAX_PROBE_SEND_COUNT = 12;
// the probes that are sent at once the first time a probe request asks for them
const u8 FIRST_PROBE_COUNT = 3;
// the NAT mapping that maps the ports per destination
const u8 NAT_MAPPING_PER_DESTINATION = 2;

// the results of GetNATTraversalResult (names are ours)
const NATTraversalResult NAT_TRAVERSAL_RESULT_DIRECT = static_cast<NATTraversalResult>(100);
const NATTraversalResult NAT_TRAVERSAL_RESULT_RELAY = static_cast<NATTraversalResult>(110);
const NATTraversalResult NAT_TRAVERSAL_RESULT_NOT_SENT = static_cast<NATTraversalResult>(200);
const NATTraversalResult NAT_TRAVERSAL_RESULT_NO_REPLY = static_cast<NATTraversalResult>(201);
const NATTraversalResult NAT_TRAVERSAL_RESULT_NO_REPLY_RELAY = static_cast<NATTraversalResult>(210);
const NATTraversalResult NAT_TRAVERSAL_RESULT_UNKNOWN = static_cast<NATTraversalResult>(999);

// (inline) the connectivity manager of the network (null if there is none)
inline ConnectivityManager* GetConnectivityManager()
{
    return Network::GetInstance() != NULL ? &Network::GetInstance()->m_ConnectivityManager : NULL;
}

// (inline; NATProperties::GetNATMapping) the mapping of the NAT
inline u8 GetNATMapping(const NATProperties& properties)
{
    return PRUDPEndPoint::s_pUnknown0x96CA28 != NULL ? 3 : properties.m_NatMapping;
}

// (inline) the probe is sent again now (without a reply: while it has probes left; with one: when
// the interval passed)
inline bool IsProbeDue(const URLProbe& probe, const Time& now)
{
    if (probe.m_Result == -1) {
        return probe.m_SendCount < probe.m_MaxSendCount;
    }
    return static_cast<s64>(now.m_Value - probe.m_LastReplyTime.m_Value) > probe.m_Interval;
}

// (inline) the same address and RVCID
inline bool IsSameStation(const StationURL& a, const StationURL& b)
{
    return a.GetAddress() == b.GetAddress() && a.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) == b.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0);
}

// (inline) the characters of the string go to the stream
inline void AppendString(ByteStream& stream, const String& string)
{
    Buffer data(string);
    stream.m_pBuffer->AppendData(data.m_pData + data.m_HeaderSize, data.m_ContentSize, static_cast<u32>(-1));
}

// (inline) the value goes to the stream
template <typename T>
inline void AppendPrimitive(ByteStream& stream, const T& value)
{
    stream.m_pBuffer->AppendData(&value, sizeof(T), static_cast<u32>(-1));
}

// (inline) the parameter of the string parameters of the URL
inline void SetStringParam(StationURL& url, const wchar_t* pKey, const String& value)
{
    url.m_StringParams.erase(String(pKey));
    url.m_StringParams[String(pKey)] = value;
}
} // namespace

// 0x0038C5E8 (name is ours)
void nn::nex::NATTraversalEngine::ResendProbes()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    for (qList<URLProbe>::iterator it = m_Probes.begin(); it != m_Probes.end(); ++it) {
        URLProbe& probe = *it;
        if (!IsProbeDue(probe, SystemClock::GetTime())) {
            continue;
        }
        // the first probes of a probe request open the NAT of this side
        bool isRepeated = true;
        u8 ttl = 0;
        if (probe.m_LastReplyTime.m_Value == 0 && probe.m_SendCount < 8 && probe.m_URL.GetParamValue(StationURLKey::PROBE_REQUEST_INITIATION, 0) != 0 &&
            probe.m_URL.GetParamValue(StationURLKey::RELAY, 0) == 0) {
            ttl = s_DummyPacketTTL;
            isRepeated = false;
        }
        u8 count = (probe.m_SendCount == 0 && !isRepeated) ? FIRST_PROBE_COUNT : 1;
        for (u8 i = 0; i < count; i++) {
            Time now = SystemClock::GetTime();
            SendProbe(PROBE_TYPE_REQUEST, &probe.m_URL, &now, ttl);
        }
        probe.m_SendCount++;
    }
}

// 0x0038C770 (name is ours)
void nn::nex::NATTraversalEngine::ProcessFinishedProbes()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    qList<u32> rvcids;
    qList<StationURL> relayURLs;
    qList<URLProbe>::iterator it = m_Probes.begin();
    while (it != m_Probes.end()) {
        URLProbe& probe = *it;
        if (IsProbeDue(probe, SystemClock::GetTime()) && probe.m_Result == -1) {
            ++it;
            continue;
        }
        if (probe.m_Result != -1) {
            // the probe got a reply: the other URLs of the station are not needed
            u32 rvcid = probe.m_URL.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0);
            qList<StationURL>::iterator itURL = m_PendingURLs.begin();
            while (itURL != m_PendingURLs.end()) {
                if (itURL->GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) != rvcid) {
                    ++itURL;
                } else {
                    itURL = m_PendingURLs.erase(itURL);
                }
            }
            rvcids.push_back(rvcid);
            m_FinishedProbes.push_back(probe);
        } else {
            // no reply: a public station without a relay waits for the relay
            if (RootTransport::GetInstance()->GetRelay()->m_IsEnabled && !String::IsEqual(m_RelayHost.m_pString, L"") && m_RelayPort != 0 &&
                probe.m_URL.GetParamValue(StationURLKey::RELAY, 0) == 0 && (probe.m_URL.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC) &&
                probe.m_URL.GetParamValue(StationURLKey::PROBE_REQUEST_INITIATION, 0) == 0) {
                relayURLs.push_back(probe.m_URL);
            } else {
                m_FinishedProbes.push_back(probe);
            }
            bool usesRelay = GetNATMapping(RootTransport::GetInstance()->GetNATProperties()) == NAT_MAPPING_PER_DESTINATION &&
                             RootTransport::GetInstance()->GetRelay()->m_IsEnabled && !(m_RelayHost == L"") && m_RelayPort != 0;
            if (usesRelay) {
                // the NAT maps the ports per destination: the public URLs go through the relay
                m_UsesRelay = true;
                for (qList<StationURL>::iterator itURL = m_PendingURLs.begin(); itURL != m_PendingURLs.end(); ++itURL) {
                    StationURL& url = *itURL;
                    if (url.GetParamValue(StationURLKey::RELAY, 0) == 0 && (url.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC)) {
                        url.SetParamValue(StationURLKey::RELAY, 1);
                        SetStringParam(url, StationURLKey::RELAY_SERVER_ADDRESS, m_RelayHost);
                        url.SetParamValue(StationURLKey::RELAY_SERVER_PORT, m_RelayPort);
                    }
                }
            }
        }
        it = m_Probes.erase(it);
    }
    // the other probes of the stations with a reply are done too
    it = m_Probes.begin();
    while (rvcids.size() != 0 && it != m_Probes.end()) {
        u32 rvcid = it->m_URL.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0);
        qList<u32>::iterator itId = rvcids.begin();
        while (itId != rvcids.end() && *itId != rvcid) {
            ++itId;
        }
        if (itId == rvcids.end()) {
            ++it;
            continue;
        }
        m_FinishedProbes.push_back(*it);
        it = m_Probes.erase(it);
    }
    // the finished probes are kept until their deadline
    it = m_FinishedProbes.begin();
    while (it != m_FinishedProbes.end()) {
        if (it->m_Deadline < SystemClock::GetTime()) {
            it = m_FinishedProbes.erase(it);
        } else {
            ++it;
        }
    }
    // the public stations without a reply wait for a traversal through the relay
    for (qList<StationURL>::iterator itURL = relayURLs.begin(); itURL != relayURLs.end(); ++itURL) {
        itURL->SetParamValue(StationURLKey::RELAY, 1);
        SetStringParam(*itURL, StationURLKey::RELAY_SERVER_ADDRESS, m_RelayHost);
        itURL->SetParamValue(StationURLKey::RELAY_SERVER_PORT, m_RelayPort);
        m_PendingURLs.push_back(*itURL);
    }
}

// 0x0038D484 slot 0x10 (name is ours)
bool nn::nex::NATTraversalEngine::RegisterUnknown(void* pUnknown)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (m_pUnknown0x0C != NULL) {
        return false;
    }
    m_pUnknown0x0C = pUnknown;
    return true;
}

// 0x0038D4F0 | fefates:bytes [tier B]
__attribute__((noinline)) bool nn::nex::NATTraversalEngine::GetUpdatedURL(const nn::nex::StationURL& url, nn::nex::StationURL* pUpdated)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    URLProbe* pProbe = m_FinishedProbes.FindProbe(url);
    if (pProbe != NULL && pProbe->m_URL != url) {
        const StationURL& updated = pProbe->m_URL;
        StationURL* pTarget = pUpdated;
        pTarget->Copy(updated);
        return true;
    }
    return false;
}

// 0x0038D5B0 slot 0x08 (name after pia::inet::NexNatTraversalProtocol::RegisterRelay)
bool nn::nex::NATTraversalEngine::RegisterRelay(nn::nex::NATRelayInterface* pInterface)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (m_pRelayInterface != NULL) {
        return false;
    }
    m_pRelayInterface = pInterface;
    m_NextUpdateTime = SystemClock::GetTime() + s_UpdateInterval;
    m_pStream = new NATTraversalStream(this);
    return true;
}

// 0x0038D6C8 (name is ours)
bool nn::nex::NATTraversalEngine::IsProbeFailed(const nn::nex::StationURL& url)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    URLProbe* pProbe = m_FinishedProbes.FindProbe(url);
    if (pProbe != NULL) {
        return pProbe->m_Result == -1;
    }
    if (m_Probes.FindProbe(url) != NULL) {
        return false;
    }
    for (qList<StationURL>::iterator it = m_PendingURLs.begin(); it != m_PendingURLs.end(); ++it) {
        if (IsSameStation(*it, url)) {
            return false;
        }
    }
    for (ProbeRequestMap::iterator it = m_ProbeRequests.begin(); it != m_ProbeRequests.end(); ++it) {
        if (IsSameStation(it->second.second, url)) {
            return false;
        }
    }
    return true;
}

// 0x0038D998 (name is ours)
void nn::nex::NATTraversalEngine::ProcessProbe(const nn::nex::StationURL& url, const u8* pData, unsigned int size)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    Buffer buffer;
    buffer.AppendData(pData, size, static_cast<u32>(-1));
    ByteStream stream(&buffer);
    u8 type;
    u32 rvcid;
    Time sendTime;
    u16 port;
    stream.ExtractPrimitive(&type);
    stream.ExtractPrimitive(&rvcid);
    stream.ExtractPrimitive(&sendTime.m_Value);
    if (type == PROBE_TYPE_REPLY) {
        stream.ExtractPrimitive(&port);
    }
    if (stream.m_IsError) {
        return;
    }
    StationURL source(url);
    source.SetParamValue(StationURLKey::RV_CONNECTION_ID, rvcid);
    URLProbe* pProbe = m_Probes.FindProbe(source);
    if (pProbe == NULL) {
        pProbe = m_FinishedProbes.FindProbe(source);
    }
    if (pProbe == NULL) {
        // a probe of the station from another URL: this side probes it too
        URLProbe* pStation = NULL;
        for (qList<URLProbe>::iterator it = m_Probes.begin(); it != m_Probes.end(); ++it) {
            if (it->m_URL.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) == rvcid) {
                pStation = &*it;
                break;
            }
        }
        if (pStation != NULL && !(source.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC)) {
            StartSendProbe(source);
        }
    }
    switch (type) {
    case PROBE_TYPE_REQUEST:
        if (pProbe != NULL) {
            pProbe->ProcessReply(source, Time(0));
        }
        SendProbe(PROBE_TYPE_REPLY, &source, &sendTime, 0);
        break;
    case PROBE_TYPE_REPLY:
        if (pProbe != NULL) {
            bool isPortChecked = RootTransport::GetInstance() != NULL &&
                                 GetNATMapping(RootTransport::GetInstance()->GetNATProperties()) == NAT_MAPPING_PER_DESTINATION &&
                                 (pProbe->m_URL.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC) && pProbe->m_URL.GetParamValue(StationURLKey::PROBE_REQUEST_INITIATION, 0) == 0;
            if (isPortChecked) {
                // the peer saw another public port of this side
                u16 publicPort = RootTransport::GetInstance()->GetNATProperties().m_PublicPort;
                if (publicPort != port) {
                    NATProperties properties = RootTransport::GetInstance()->GetNATProperties();
                    properties.m_PublicPort = port;
                    RootTransport::GetInstance()->m_NATProperties = properties;
                }
            }
            pProbe->ProcessReply(source, sendTime);
        }
        break;
    }
}

// 0x0038DE30 | fefates:bytes-fuzzy [tier B]
void nn::nex::NATTraversalEngine::StartSendProbe(const nn::nex::StationURL& url)
{
    URLProbe* pProbe = m_Probes.FindProbe(url);
    if (pProbe != NULL) {
        pProbe->m_Deadline = SystemClock::GetTime() + s_ProbeTimeout;
        return;
    }
    StationURL target(url);
    if (RootTransport::GetInstance()->GetRelay()->m_IsEnabled && target.GetParamValue(StationURLKey::RELAY, 0) != 0) {
        // the probes go through the relay server of the station
        bool isIncomplete = String::IsEqual(target.GetRelayAddress().m_pString, L"") || static_cast<u16>(target.GetParamValue(StationURLKey::RELAY_PORT, 0)) == 0 ||
                            String::IsEqual(target.GetRelayServerAddress().m_pString, L"") || static_cast<u16>(target.GetParamValue(StationURLKey::RELAY_SERVER_PORT, 0)) == 0;
        if (isIncomplete) {
            m_FinishedProbes.push_back(URLProbe(target, s_ProbeTimeout, PROBE_INTERVAL, MAX_PROBE_SEND_COUNT));
            return;
        }
        target.SetAddress(target.GetRelayAddress().m_pString);
        target.SetPortNumber(static_cast<u16>(target.GetParamValue(StationURLKey::RELAY_PORT, 0)));
        InetAddress relayAddress(target.GetRelayAddress().m_pString, static_cast<u16>(target.GetParamValue(StationURLKey::RELAY_PORT, 0)));
        InetAddress serverAddress(target.GetRelayServerAddress().m_pString, static_cast<u16>(target.GetParamValue(StationURLKey::RELAY_SERVER_PORT, 0)));
        RootTransport::GetInstance()->GetRelay()->m_pStream->m_RoutingTable.Add(relayAddress, serverAddress, true);
        SendRelayProbe(&serverAddress);
    }
    m_Probes.push_back(URLProbe(target, s_ProbeTimeout, PROBE_INTERVAL, MAX_PROBE_SEND_COUNT));
}

// 0x0038E1B0 slot 0x14 (name is ours)
bool nn::nex::NATTraversalEngine::UnregisterUnknown()
{
    ScopedCS lock(Scheduler::GetInstanceInline()->m_Lock);
    if (m_pUnknown0x0C != NULL) {
        m_pUnknown0x0C = NULL;
        return true;
    }
    return false;
}

// 0x0038E220 (name after pia::inet::NexNatTraversalProtocol::sendDummyPacket)
void nn::nex::NATTraversalEngine::SendDummyPacket(const nn::nex::StationURL& url, unsigned char ttl)
{
    StationURL target(url);
    target.SetPortNumber(s_NATCheckPort);
    target.SetURLType(StationURL::URL_TYPE_UDP);
    Buffer* pBuffer = new Buffer();
    ByteStream stream;
    AppendString(stream, String(L"Dummy"));
    // (sic: the data is the buffer object of the stream)
    pBuffer->AppendData(stream.m_pBuffer, stream.m_pBuffer->m_ContentSize, static_cast<u32>(-1));
    for (u32 i = 0; i < s_DummyPacketCount; i++) {
        if (m_pSender != NULL) {
            m_pSender->SendTo(&target, pBuffer->m_pData + pBuffer->m_HeaderSize, pBuffer->m_ContentSize, ttl);
        } else if (m_pStream != NULL) {
            m_pStream->Send(target.GetInetAddress(), m_pStream->m_Type, m_pStream->m_Port, pBuffer, ttl, 0);
        }
    }
    pBuffer->ReleaseRef();
}

// 0x0038E420 (name is ours)
void nn::nex::NATTraversalEngine::SendRelayProbe(const nn::nex::InetAddress* pAddress)
{
    StationURL target;
    target.SetInetAddress(pAddress);
    target.SetURLType(StationURL::URL_TYPE_UDP);
    ByteStream stream;
    u8 type = PROBE_TYPE_REQUEST;
    AppendPrimitive(stream, type);
    AppendPrimitive(stream, m_LocalCid);
    Time now = SystemClock::GetTime();
    stream.Append(&now);
    Buffer* pBuffer = stream.m_pBuffer;
    for (u32 i = 0; i < s_DummyPacketCount; i++) {
        if (m_pSender != NULL) {
            m_pSender->SendTo(&target, pBuffer->m_pData + pBuffer->m_HeaderSize, pBuffer->m_ContentSize, 0);
        } else if (m_pStream != NULL) {
            m_pStream->Send(target.GetInetAddress(), m_pStream->m_Type, m_pStream->m_Port, pBuffer, 0, 0);
        }
    }
}

// 0x0038E584 (name is ours)
void nn::nex::NATTraversalEngine::SendServerKeepAlive(bool unknown)
{
    StationURL target(String(RootTransport::GetInstance()->m_NATCheckURLs[0]->CStr()).m_pString);
    target.SetPortNumber(s_NATCheckPort);
    target.SetURLType(StationURL::URL_TYPE_UDP);
    Buffer* pBuffer = new Buffer();
    ByteStream stream;
    AppendString(stream, String(L"Dummy"));
    // (sic: the data is the buffer object of the stream)
    pBuffer->AppendData(stream.m_pBuffer, stream.m_pBuffer->m_ContentSize, static_cast<u32>(-1));
    for (u32 i = 0; i < s_DummyPacketCount; i++) {
        RootTransport::GetInstance()->SendRaw(&target, pBuffer);
    }
    pBuffer->ReleaseRef();
}

// 0x0038E7F4 slot 0x0C (name after pia::inet::NexNatTraversalProtocol::UnregisterRelay)
bool nn::nex::NATTraversalEngine::UnregisterRelay()
{
    ScopedCS lock(Scheduler::GetInstanceInline()->m_Lock);
    if (m_pRelayInterface == NULL) {
        return false;
    }
    if (m_pStream != NULL) {
        delete m_pStream;
    }
    m_pStream = NULL;
    m_pRelayInterface = NULL;
    return true;
}

// 0x0038E880 (name is ours)
void nn::nex::NATTraversalEngine::ProcessPendingURLs()
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    while (m_PendingURLs.size() != 0) {
        if (!m_UsesRelay) {
            // the probes to public URLs are limited
            u32 publicCount = 0;
            for (qList<URLProbe>::iterator it = m_Probes.begin(); it != m_Probes.end(); ++it) {
                if (it->m_URL.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC) {
                    publicCount++;
                }
            }
            u8 mapping = GetNATMapping(RootTransport::GetInstance()->GetNATProperties());
            if (publicCount >= (mapping == NAT_MAPPING_PER_DESTINATION ? 1 : s_MaxProbeCount)) {
                break;
            }
            if (m_pCheckAndRelayJob != NULL) {
                break;
            }
        }
        StationURL& url = m_PendingURLs.front();
        String publicAddress(RootTransport::GetInstance()->GetNATProperties().m_PublicAddress);
        bool isSamePublicAddress = url.GetInetAddress()->GetAddressStr() == publicAddress;
        // the station of the URL starts the probes (it asked for the probe request)
        bool isInitiator = url.GetParamValue(StationURLKey::PROBE_REQUEST_INITIATION, 0) == 0;
        qList<StationURL> ownURLs;
        {
            Network* pNetwork = Network::GetInstance();
            ScopedCS urlLock(pNetwork->m_StationUrls.m_Lock);
            ownURLs = pNetwork->m_StationUrls.m_List;
        }
        for (qList<StationURL>::iterator it = ownURLs.begin(); it != ownURLs.end(); ++it) {
            StationURL& own = *it;
            if (!(own.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC)) {
                // a private URL only for a station behind the same NAT
                if (!isSamePublicAddress) {
                    continue;
                }
                if (isInitiator && url.GetParamValue(StationURLKey::RELAY, 0) != 0) {
                    continue;
                }
            }
            StationURL source(own);
            source.SetParamValue(StationURLKey::RV_CONNECTION_ID, m_LocalCid);
            source.SetParamValue(StationURLKey::PROBE_REQUEST_INITIATION, isInitiator);
            source.SetParamValue(StationURLKey::PROBE_REQUEST_ID, url.GetParamValue(StationURLKey::PROBE_REQUEST_ID, 0));
            if (Network::GetInstance()->m_pRootTransport->GetRelay()->m_IsEnabled) {
                InetAddress relayAddress(Network::GetInstance()->m_pRootTransport->GetRelay()->m_Address);
                SetStringParam(source, StationURLKey::RELAY_ADDRESS, relayAddress.GetAddressStr());
                source.SetParamValue(StationURLKey::RELAY_PORT, ByteSwap16(relayAddress.m_SockAddr.m_Port));
            }
            qList<StationURL> targets;
            targets.push_back(url);
            bool isCheckAndRelay = (own.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC) &&
                                   GetNATMapping(RootTransport::GetInstance()->GetNATProperties()) == NAT_MAPPING_PER_DESTINATION && url.GetParamValue(StationURLKey::RELAY, 0) == 0;
            if (isCheckAndRelay) {
                // the NAT maps the ports per destination: the job checks the next port first
                bool isPortPreserved = RootTransport::GetInstance()->GetNATProperties().m_IsPortPreserved;
                if (isPortPreserved) {
                    SendDummyPacket(url, s_DummyPacketTTL);
                }
                if (m_CallContext.m_State != CallContext::STATE_AVAILABLE) {
                    m_CallContext.Reset();
                }
                m_pCheckAndRelayJob = new JobCheckAndRelay(&m_CallContext, targets, source);
                Scheduler::GetInstance()->Queue(m_pCheckAndRelayJob, false);
            } else {
                if (url.GetParamValue(StationURLKey::RELAY, 0) != 0 && (own.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC)) {
                    // the station of the URL is behind its relay server
                    SetStringParam(source, StationURLKey::RELAY_SERVER_ADDRESS, url.GetRelayServerAddress());
                    source.SetParamValue(StationURLKey::RELAY_SERVER_PORT, static_cast<u16>(url.GetParamValue(StationURLKey::RELAY_SERVER_PORT, 0)));
                    source.SetParamValue(StationURLKey::RELAY, 1);
                } else if (own.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC) {
                    source.SetPortNumber(RootTransport::GetInstance()->GetNATProperties().m_PublicPort);
                } else {
                    source.SetPortNumber(RootTransport::s_WellKnownPortNumber.Get());
                }
                m_pRelayInterface->RelayProbeRequest(targets, source);
                if (!isInitiator) {
                    StartSendProbe(url);
                }
            }
        }
        if (isInitiator) {
            // the peer has until the deadline for the probes
            std::pair<Time, StationURL>& request = m_ProbeRequests.operator[](url.GetParamValue(StationURLKey::PROBE_REQUEST_ID, 0));
            request = std::pair<Time, StationURL>(SystemClock::GetTime() + s_ProbeRequestTimeout, url);
        }
        m_PendingURLs.erase(m_PendingURLs.begin());
    }
}

// 0x0038F5C0 | fefates:callgraph [tier C]
bool nn::nex::NATTraversalEngine::PrepareNATTraversal(nn::nex::StationURL url)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (m_pRelayInterface == NULL) {
        return false;
    }
    if (url.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) == 0) {
        return false;
    }
    url.SetParamValue(StationURLKey::PROBE_REQUEST_ID, m_NextPRID++);
    if (ShouldUseRelay(url, false)) {
        url.SetParamValue(StationURLKey::RELAY, 1);
        url.SetRelayServerAddress(m_RelayHost);
        url.SetParamValue(StationURLKey::RELAY_SERVER_PORT, m_RelayPort);
    }
    qList<StationURL>::iterator it = m_PendingURLs.begin();
    for (; it != m_PendingURLs.end(); ++it) {
        if (IsSameStation(*it, url)) {
            break;
        }
    }
    if (it != m_PendingURLs.end()) {
        return false;
    }
    if (m_Probes.FindProbe(url) != NULL || m_FinishedProbes.FindProbe(url) != NULL) {
        return false;
    }
    m_PendingURLs.push_back(url);
    return true;
}

// 0x0038F7EC (name is ours)
void nn::nex::NATTraversalEngine::ProcessExpiredProbeRequests(const nn::nex::Time& now)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    ProbeRequestMap::iterator it = m_ProbeRequests.begin();
    while (it != m_ProbeRequests.end()) {
        if (it->second.first < now) {
            m_FinishedProbes.push_back(URLProbe(it->second.second, s_ProbeTimeout, PROBE_INTERVAL, MAX_PROBE_SEND_COUNT));
            ProbeRequestMap::iterator current = it;
            ++it;
            m_ProbeRequests.erase(current);
        } else {
            ++it;
        }
    }
}

// 0x0038FA28 | fefates:callgraph [tier C]
nn::nex::NATTraversalResult nn::nex::NATTraversalEngine::GetNATTraversalResult(unsigned int rvcid)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    URLProbe* pProbe = NULL;
    for (qList<URLProbe>::iterator it = m_FinishedProbes.begin(); it != m_FinishedProbes.end(); ++it) {
        if (it->m_URL.GetParamValue(StationURLKey::RV_CONNECTION_ID, 0) == rvcid) {
            pProbe = &*it;
            break;
        }
    }
    if (pProbe == NULL) {
        return NAT_TRAVERSAL_RESULT_UNKNOWN;
    }
    if (pProbe->m_Result != -1) {
        if (pProbe->m_URL.GetParamValue(StationURLKey::RELAY, 0) != 0) {
            return NAT_TRAVERSAL_RESULT_RELAY;
        }
        return NAT_TRAVERSAL_RESULT_DIRECT;
    }
    if (pProbe->m_SendCount == 0) {
        return NAT_TRAVERSAL_RESULT_NOT_SENT;
    }
    if (pProbe->m_URL.GetParamValue(StationURLKey::RELAY, 0) != 0) {
        return NAT_TRAVERSAL_RESULT_NO_REPLY_RELAY;
    }
    return NAT_TRAVERSAL_RESULT_NO_REPLY;
}

// 0x0038FB78 slot 0x18 (name is ours)
bool nn::nex::NATTraversalEngine::SetConnectivityUnknown(unsigned int value)
{
    if (Network::GetInstance() != NULL && &Network::GetInstance()->m_ConnectivityManager != NULL) {
        Network* pNetwork = Network::GetInstance();
        bool isSet = pNetwork->m_ConnectivityManager.m_Unknown0x18 == 0;
        if (isSet) {
            pNetwork->m_ConnectivityManager.m_Unknown0x18 = value;
        }
        return isSet;
    }
    return false;
}

// 0x0038FBC0 slot 0x1C (name is ours)
bool nn::nex::NATTraversalEngine::ClearConnectivityUnknown()
{
    if (Network::GetInstance() != NULL && &Network::GetInstance()->m_ConnectivityManager != NULL) {
        Network* pNetwork = Network::GetInstance();
        bool isCleared = pNetwork->m_ConnectivityManager.m_Unknown0x18 != 0;
        if (isCleared) {
            pNetwork->m_ConnectivityManager.m_Unknown0x18 = 0;
        }
        return isCleared;
    }
    return false;
}

// 0x0038FC08 (name is ours)
void nn::nex::NATTraversalEngine::DoWork()
{
    Time now = SystemClock::s_LastTime;
    if (m_IsServerKeepAlive && m_ServerKeepAliveTime < now) {
        SendServerKeepAlive(false);
        m_ServerKeepAliveTime = now + s_ServerKeepAliveInterval;
    }
    if (m_NextUpdateTime < now) {
        ProcessPendingURLs();
        ResendProbes();
        ProcessFinishedProbes();
        m_NextUpdateTime = now + s_UpdateInterval;
        if (m_CallContext.m_State == CallContext::STATE_FAILURE || m_CallContext.m_State == CallContext::STATE_SUCCESS) {
            // the JobCheckAndRelay is done
            m_pCheckAndRelayJob = NULL;
            m_CallContext.Reset();
        }
        ProcessExpiredProbeRequests(now);
    }
}

// 0x0038FD30 (name after pia::inet::NexNatTraversalProtocol::sendProbe)
void nn::nex::NATTraversalEngine::SendProbe(unsigned char type, const nn::nex::StationURL* itURL, const nn::nex::Time* pSendTime, unsigned char ttl)
{
    ByteStream stream;
    AppendPrimitive(stream, type);
    AppendPrimitive(stream, m_LocalCid);
    stream.Append(pSendTime);
    if (type == PROBE_TYPE_REPLY) {
        // the port the probe came from
        u16 port = itURL->GetPortNumber();
        AppendPrimitive(stream, port);
    }
    if (m_pSender != NULL) {
        Buffer* pBuffer = stream.m_pBuffer;
        m_pSender->SendTo(itURL, pBuffer->m_pData + pBuffer->m_HeaderSize, pBuffer->m_ContentSize, ttl);
    } else {
        m_pStream->Send(itURL->GetInetAddress(), m_pStream->m_Type, m_pStream->m_Port, stream.m_pBuffer, ttl, 0);
    }
}

// 0x0038FE80 | fefates:bytes [tier B]
nn::nex::NATTraversalEngine::NATTraversalEngine()
    : m_Unknown0x04(0), m_pRelayInterface(NULL), m_pUnknown0x0C(NULL), m_pStream(NULL), m_pSender(NULL), m_NextUpdateTime(0),
      m_pCheckAndRelayJob(NULL), m_IsServerKeepAlive(false), m_ServerKeepAliveTime(), m_NextPRID(0), m_RelayHost(L""), m_RelayPort(0), m_UsesRelay(false)
{
    // nothing to do
}

// 0x0039006C slot 0x00 | fefates:bytes
// 0x0039003C (deleting dtor)
nn::nex::NATTraversalEngine::~NATTraversalEngine()
{
    // nothing to do
}

// 0x0072C200 | fefates:callgraph [tier C]
bool nn::nex::NATTraversalEngine::ShouldUseRelay(const nn::nex::StationURL& url, bool checkURL) const
{
    if (!RootTransport::GetInstance()->GetRelay()->m_IsEnabled) {
        return false;
    }
    if (String::IsEqual(m_RelayHost.m_pString, L"")) {
        return false;
    }
    if (m_RelayPort == 0) {
        return false;
    }
    if (checkURL && (url.GetParamValue(StationURLKey::RELAY, 0) != 0 || !(url.GetParamValue(StationURLKey::TYPE, 0) & StationURL::TYPE_PUBLIC))) {
        return false;
    }
    return m_UsesRelay;
}

} // namespace nex
} // namespace nn

