#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_HMACChecksum.h"
#include "nn/nex/nex_Key.h"
#include "nn/nex/nex_MD5ChecksumWithKey.h"
#include "nn/nex/nex_NATTraversalEngine.h"
#include "nn/nex/nex_SocketDriver.h"
#include "nn/nex/nex_StationURL.h"
#include "nn/nex/nex_Stream.h"
#include "nn/nex/nex_StreamSettings.h"
#include "nn/nex/nex_TransportAdapter.h"
#include "nn/nex/nex_UDPTransport.h"
#include "nn/nex/nex_ZLibCompression.h"

#include <string.h>

namespace nn {
namespace nex {
// the object of the platform that makes the transport adapter (PRUDPEndPoint)
extern void* g_pUnknown0x96CA28;

namespace {
// the key of the P2P checksum unless one is configured
const u8 DEFAULT_P2P_KEY[8] = {1, 2, 3, 4, 5, 6, 7, 8};
const u32 DEFAULT_CHECKSUM_KEY_LENGTH = 16;
// the stream types whose settings get the algorithms
const Stream::Type STREAM_TYPE_DO = static_cast<Stream::Type>(1);
const Stream::Type STREAM_TYPE_RV = static_cast<Stream::Type>(2);
const Stream::Type STREAM_TYPE_RV_SECURE = static_cast<Stream::Type>(3);
const Stream::Type STREAM_TYPE_P2P_8 = static_cast<Stream::Type>(8);
const Stream::Type STREAM_TYPE_P2P_9 = static_cast<Stream::Type>(9);
const Stream::Type STREAM_TYPE_SECURE = static_cast<Stream::Type>(10);

// slot 0x08 / 0x0C of the platform factory: makes / deletes the transport adapter
typedef TransportAdapter* (*CreateAdapterFunction)(void* pFactory);
typedef void (*DeleteAdapterFunction)(void* pFactory, TransportAdapter* pAdapter);
inline TransportAdapter* CreateTransportAdapter(void* pFactory)
{
    return reinterpret_cast<CreateAdapterFunction>((*reinterpret_cast<void***>(pFactory))[2])(pFactory);
}
inline void DeleteTransportAdapter(void* pFactory, TransportAdapter* pAdapter)
{
    reinterpret_cast<DeleteAdapterFunction>((*reinterpret_cast<void***>(pFactory))[3])(pFactory, pAdapter);
}

// (inline) the key of the checksum if its length is allowed
inline void SetChecksumKey(KeyedChecksumAlgorithm* pAlgorithm, const Key& key)
{
    u32 length = key.GetLength();
    if (length >= pAlgorithm->m_MinKeyLength && length <= pAlgorithm->m_MaxKeyLength) {
        pAlgorithm->m_Key = key;
        pAlgorithm->KeyHasChanged();
    }
}
} // namespace

// the default key of the checksum of the secure streams (name is ours)
// 0x0096CDF4
u8 g_DefaultChecksumKey[] = {
    0x26, 0xC3, 0x1F, 0x38, 0x1E, 0x46, 0xD6, 0xEB, 0x38, 0xE1, 0xAF, 0x6A, 0xB7, 0x0D, 0x11, 0x09,
};

// 0x0096C925 (name is ours)
u8 g_CompressionMode = 0;
// 0x0096C926 (name is ours)
bool g_UsesEncryption = true;
// 0x0096C927 (name is ours)
bool g_UsesSecureChecksum = true;
// 0x0096C928 (name is ours)
bool g_UsesP2PChecksum = true;
// 0x0096C9A4 (name is ours)
s32 g_CompressionWindowBits = -1;
// 0x0096C9A8 (name is ours)
s32 g_CompressionMemoryLevel = -1;
// 0x0096C9A0 (name is ours)
u32 g_P2PChecksumKeyLength = 0;
// 0x00AE0478 (name is ours)
u8 g_P2PChecksumKey[32];

// 0x003D263C (name is ours)
void nn::nex::Network::AddStationURL(const nn::nex::StationURL& url)
{
    ScopedCS lock(m_StationUrls.m_Lock);
    for (qList<StationURL>::iterator it = m_StationUrls.m_List.begin(); it != m_StationUrls.m_List.end(); ++it) {
        if (it->GetAddress() == url.GetAddress() && it->GetPortNumber() == url.GetPortNumber()) {
            return;
        }
    }
    m_StationUrls.push_back(url);
}

// 0x003D2828 | fefates:callgraph [tier C]
nn::nex::Network* nn::nex::Network::GetInstance()
{
    u32 context = PseudoSingleton::GetCurrentContext();
    InstanceControl* pInstance = InstanceTable::s_Instance.GetInstance(KIND, context);
    if (pInstance == NULL) {
        return NULL;
    }
    return static_cast<Network*>(pInstance->m_pOwner);
}

// 0x003D2980 | fefates:bytes [tier B]
void nn::nex::Network::ReleaseInstance()
{
    GetInstance()->ReleaseRef();
}

// 0x003D29D0 (name is ours)
bool nn::nex::Network::UpdateStationURL(const nn::nex::StationURL& url)
{
    ScopedCS lock(m_StationUrls.m_Lock);
    for (qList<StationURL>::iterator it = m_StationUrls.m_List.begin(); it != m_StationUrls.m_List.end(); ++it) {
        if (it->GetAddress() == url.GetAddress()) {
            m_StationUrls.m_List.erase(it);
            ScopedCS listLock(m_StationUrls.m_Lock);
            m_StationUrls.m_List.push_back(url);
            return true;
        }
    }
    return false;
}

// 0x003D2BB0 | fefates:callgraph [tier C]
bool nn::nex::Network::ReplaceLocalURL(const nn::nex::StationURL& target, const nn::nex::StationURL& url)
{
    ScopedCS lock(m_StationUrls.m_Lock);
    for (qList<StationURL>::iterator it = m_StationUrls.m_List.begin(); it != m_StationUrls.m_List.end(); ++it) {
        if (it->GetAddress() == target.GetAddress() && it->GetPortNumber() == target.GetPortNumber()) {
            it->Copy(url);
            return true;
        }
    }
    return false;
}

// 0x003D2D04 | fefates:callgraph [tier C]
void nn::nex::Network::InitP2PChecksumAlgorithmKey()
{
    MD5ChecksumWithKey* pChecksum = m_pP2PChecksum;
    if (g_P2PChecksumKeyLength != 0) {
        Key key(g_P2PChecksumKey, g_P2PChecksumKeyLength);
        SetChecksumKey(pChecksum, key);
    } else {
        Key key(g_DefaultChecksumKey, DEFAULT_CHECKSUM_KEY_LENGTH);
        SetChecksumKey(pChecksum, key);
    }
}

// 0x003D2DC4 (name is ours)
void nn::nex::Network::AcquireInstance()
{
    if (GetInstance() != NULL) {
        GetInstance()->AcquireRef();
    } else {
        new Network();
    }
}

// 0x003D2E14 | fefates:callgraph [tier C]
nn::nex::Network::Network()
    : m_Lock(LOCK_LEVEL), m_Singleton(KIND), m_StationUrls(1), m_IdLock(LOCK_LEVEL), m_FaultLock(LOCK_LEVEL)
{
    {
        ScopedCS lock(InstanceTable::s_Lock);
        m_Singleton.m_pOwner = this;
    }
    Core::AcquireInstance();
    m_pTransportAdapter = NULL;
    if (g_pUnknown0x96CA28 != NULL) {
        m_pTransportAdapter = CreateTransportAdapter(g_pUnknown0x96CA28);
        TransportAdapter::s_pInstance = m_pTransportAdapter;
    } else {
        TransportAdapter::s_pInstance = &TransportAdapter::s_DefaultInstance;
    }
    if (TransportAdapter::s_pInstance->m_pSocketDriver != NULL) {
        SocketDriver::s_pInstance = TransportAdapter::s_pInstance->m_pSocketDriver;
    }
    TransportAdapter::s_pInstance->Load();
    m_pRootTransport = new UDPTransport();
    m_pRootTransport->Start();
    m_pNATTraversalEngine = new NATTraversalEngine();
    m_pCompression = NULL;
    if (g_CompressionMode != 0 && g_CompressionMode == 1) {
        m_pCompression = new ZLibCompression(g_CompressionWindowBits, g_CompressionMemoryLevel);
    }
    Stream::GetSettings(STREAM_TYPE_RV_SECURE)->m_pCompressionAlgorithm = m_pCompression;
    Stream::GetSettings(STREAM_TYPE_RV)->m_pCompressionAlgorithm = m_pCompression;
    if (g_UsesEncryption) {
        Stream::GetSettings(STREAM_TYPE_RV_SECURE)->m_pEncryptionAlgorithm = &m_Encryption;
        Stream::GetSettings(STREAM_TYPE_RV)->m_pEncryptionAlgorithm = &m_Encryption;
    }
    m_pChecksum = new HMACChecksum();
    u8 key[sizeof(DEFAULT_P2P_KEY)];
    memcpy(key, DEFAULT_P2P_KEY, sizeof(key));
    g_P2PChecksumKeyLength = sizeof(key);
    memcpy(g_P2PChecksumKey, key, sizeof(key));
    m_pP2PChecksum = new MD5ChecksumWithKey();
    {
        HMACChecksum* pChecksum = m_pChecksum;
        Key defaultKey(g_DefaultChecksumKey, DEFAULT_CHECKSUM_KEY_LENGTH);
        SetChecksumKey(pChecksum, defaultKey);
    }
    InitP2PChecksumAlgorithmKey();
    if (g_UsesSecureChecksum) {
        Stream::GetSettings(STREAM_TYPE_SECURE)->m_pChecksumAlgorithm = m_pChecksum;
    }
    if (g_UsesP2PChecksum) {
        if (Stream::GetSettings(STREAM_TYPE_P2P_9)->m_pChecksumAlgorithm == NULL) {
            Stream::GetSettings(STREAM_TYPE_P2P_9)->m_pChecksumAlgorithm = m_pP2PChecksum;
        }
        if (Stream::GetSettings(STREAM_TYPE_DO)->m_pChecksumAlgorithm == NULL) {
            Stream::GetSettings(STREAM_TYPE_DO)->m_pChecksumAlgorithm = m_pP2PChecksum;
        }
        if (Stream::GetSettings(STREAM_TYPE_P2P_8)->m_pChecksumAlgorithm == NULL) {
            Stream::GetSettings(STREAM_TYPE_P2P_8)->m_pChecksumAlgorithm = m_pP2PChecksum;
        }
    }
    StreamSettings* pSettings = Stream::GetSettings(STREAM_TYPE_SECURE);
    if (pSettings->m_UsesKey) {
        pSettings->m_Unknown0xA0 = 1;
    }
}

// 0x003D3434 slot 0x00
// 0x003D3404 (deleting dtor)
nn::nex::Network::~Network()
{
    SocketDriver::s_pInstance = SocketDriver::s_pDefaultInstance;
    if (TransportAdapter::s_pInstance != NULL) {
        TransportAdapter::s_pInstance->Unload();
    }
    if (m_pNATTraversalEngine->m_CallContext.m_State == CallContext::STATE_CALL_IN_PROGRESS) {
        m_pNATTraversalEngine->m_CallContext.Cancel(CallContext::STATE_CANCELLED);
    }
    if (m_pNATTraversalEngine != NULL) {
        delete m_pNATTraversalEngine;
    }
    m_pNATTraversalEngine = NULL;
    if (m_pRootTransport != NULL) {
        delete m_pRootTransport;
    }
    m_pRootTransport = NULL;
    Core::ReleaseInstance();
    if (m_pTransportAdapter != NULL) {
        DeleteTransportAdapter(g_pUnknown0x96CA28, m_pTransportAdapter);
        m_pTransportAdapter = NULL;
    }
    if (m_pCompression != NULL) {
        delete m_pCompression;
        m_pCompression = NULL;
    }
    if (Stream::GetSettings(STREAM_TYPE_P2P_9)->m_pChecksumAlgorithm == m_pP2PChecksum) {
        Stream::GetSettings(STREAM_TYPE_P2P_9)->m_pChecksumAlgorithm = NULL;
    }
    if (Stream::GetSettings(STREAM_TYPE_DO)->m_pChecksumAlgorithm == m_pP2PChecksum) {
        Stream::GetSettings(STREAM_TYPE_DO)->m_pChecksumAlgorithm = NULL;
    }
    if (Stream::GetSettings(STREAM_TYPE_P2P_8)->m_pChecksumAlgorithm == m_pP2PChecksum) {
        Stream::GetSettings(STREAM_TYPE_P2P_8)->m_pChecksumAlgorithm = NULL;
    }
    if (m_pChecksum != NULL) {
        delete m_pChecksum;
    }
    if (m_pP2PChecksum != NULL) {
        delete m_pP2PChecksum;
    }
}

// 0x0072E438 (name is ours)
void nn::nex::Network::GetStationURLs(nn::nex::qList<nn::nex::StationURL>& urls)
{
    ScopedCS lock(m_StationUrls.m_Lock);
    urls = m_StationUrls.m_List;
}

// 0x007D6DE8
// 0x007D6D90 (deleting dtor)
template qProtectedList<StationURL>::~qProtectedList();

} // namespace nex
} // namespace nn
