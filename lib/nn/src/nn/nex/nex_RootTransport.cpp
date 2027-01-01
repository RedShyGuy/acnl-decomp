#include "nn/nex/nex_RootTransport.h"
#include "byteswap.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_InstanceTable.h"
#include "nn/nex/nex_Network.h"
#include "nn/nex/nex_Platform.h"
#include "nn/nex/nex_PseudoSingleton.h"
#include "nn/nex/nex_Relay.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_StationURL.h"
#include "nn/nex/nex_StringConversion.h"
#include "nn/nex/nex_StringStream.h"
#include "nn/nex/nex_VirtualFilterDevice.h"
#include "nn/nex/nex_ResultCodes.h"
#include "nn/nex/nex_InetAddress.h"
#include "nn/socket/socket_Api.h"
#include "nn/socket/socket_Types.h"

#include <wchar.h>

namespace nn {
namespace nex {
namespace {

// slot 0x08 of a data handler: true if it took the data
typedef bool (*HandleDataFunction)(void* pHandler, Buffer* pData, StationURL* pURL);
inline HandleDataFunction GetHandleDataFunction(void* pHandler)
{
    return reinterpret_cast<HandleDataFunction>((*reinterpret_cast<void***>(pHandler))[2]);
}

// (inline) the dotted text of the address
inline void ToAddressText(const InetAddress& address, wchar_t* pText)
{
    char text[InetAddress::ADDRESS_LENGTH];
    pText[0] = L'\0';
    nn::socket::InetNtoP(nn::socket::AF_INET, &address.m_SockAddr.m_Address, text, InetAddress::ADDRESS_LENGTH);
    StringConversion::Char8_2T(text, pText, InetAddress::ADDRESS_WIDE_LENGTH * sizeof(wchar_t));
}

// (inline) the URL of the address and port for a NAT check
inline void SetNATCheckURL(StringStream* pStream, const wchar_t* pAddress, unsigned short port)
{
    pStream->Clear();
    *pStream << L"prudp:/address=" << pAddress << L";port=" << static_cast<int>(port);
}
} // namespace

// 0x00ADDE38 (name is ours)
PseudoGlobalVariable<u16> RootTransport::s_WellKnownPortNumber(9203);
// 0x0096C9AC (name is ours)
s32 RootTransport::s_CheckAndRelayTimeout = 60000;
// 0x0096CA5C (name is ours)
const wchar_t* g_pNATCheckServerName1 = L"nncs1.app.nintendowifi.net";
// 0x0096CA60 (name is ours)
const wchar_t* g_pNATCheckServerName2 = L"nncs2.app.nintendowifi.net";
// 0x0096CA64 (name is ours)
u32 g_Unknown0x96CA64 = 0;
// 0x0096CA68 (name is ours)
u32 g_Unknown0x96CA68 = 0;
// 0x0096CA6C (name is ours)
u32 g_Unknown0x96CA6C = 0;
// 0x0096CA70 (name is ours)
u32 g_Unknown0x96CA70 = 0;
// 0x0096CA74 (name is ours)
u32 g_Unknown0x96CA74 = 0;
// 0x0096CA78 (name is ours)
u32 g_Unknown0x96CA78 = 0;
// 0x0096CAB8 (name is ours)
s64 g_Unknown0x96CAB8 = 0x7FFFFFFFFFFFFFFFLL;
// 0x0096CAC0 (name is ours)
u64 g_Unknown0x96CAC0 = 0x80060010;
// 0x0096CAC8 (name is ours)
u64 g_Unknown0x96CAC8 = 0x80060012;

// (the original has more globals that only functions use that the linker removed; name is ours)
void ResetUnknownGlobals()
{
    g_Unknown0x96CA64 = 0;
    g_Unknown0x96CA68 = 0;
    g_Unknown0x96CA6C = 0;
    g_Unknown0x96CA70 = 0;
    g_Unknown0x96CA74 = 0;
    g_Unknown0x96CA78 = 0;
    g_Unknown0x96CAB8 = 0x7FFFFFFFFFFFFFFFLL;
    g_Unknown0x96CAC0 = 0x80060010;
    g_Unknown0x96CAC8 = 0x80060012;
}

// 0x0036AED4 slot 0x08
nn::nex::qResult nn::nex::RootTransport::Start()
{
    return qResult(RESULT_SUCCESS);
}

// 0x0036B04C (name is ours)
bool nn::nex::RootTransport::ReceiveUnhandled(nn::nex::Buffer* pData, const nn::nex::InetAddress* pAddress)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    for (qList<void*>::iterator it = m_DataHandlers.begin(); it != m_DataHandlers.end(); ++it) {
        StationURL url;
        url.ValidateData();
        url.m_pAddress->m_SockAddr = pAddress->m_SockAddr;
        url.m_IsFormatted = false;
        if (GetHandleDataFunction(*it)(*it, pData, &url)) {
            return false;
        }
    }
    return true;
}

// 0x0036B148 | fefates:callgraph [tier C]
void nn::nex::RootTransport::SetNATProperties(const nn::nex::NATProperties& properties)
{
    m_NATProperties = properties;
}

// 0x0036B1A0 (name is ours)
bool nn::nex::RootTransport::ResolveRelayAddress()
{
    if (!GetRelay()->m_IsEnabled || m_IsRelayAddressResolved) {
        return true;
    }
    if (m_RelayServerName.m_pString != NULL && wcslen(m_RelayServerName.m_pString) != 0) {
        *reinterpret_cast<u32*>(&m_RelayAddress.m_SockAddr) = 0;
        m_RelayAddress.m_SockAddr.m_Address = 0;
        m_RelayAddress.m_SockAddr.m_Family = nn::socket::AF_INET;
        m_RelayAddress.m_SockAddr.m_Port = ByteSwap16(RELAY_PORT);
        if (!m_RelayAddress.SetAddress(m_RelayServerName.m_pString)) {
            return false;
        }
    }
    m_IsRelayAddressResolved = ByteSwap32(m_RelayAddress.m_SockAddr.m_Address) != 0;
    return true;
}

// 0x0036B24C | mk7dlp:bytes [tier A]
u16 nn::nex::RootTransport::GetNextPortNumber()
{
    u32 offset = Platform::GetRandomNumber(0x3FFF);
    return offset + 0xC000;
}

// 0x0036B268 (name is ours)
s32 nn::nex::RootTransport::GetCheckAndRelayTimeout()
{
    return s_CheckAndRelayTimeout;
}

// 0x0036B278
u16 nn::nex::RootTransport::GetWellKnownPortNumber()
{
    return s_WellKnownPortNumber.Get();
}

// 0x0036B2C4
void nn::nex::RootTransport::SetWellKnownPortNumber(unsigned short port)
{
    s_WellKnownPortNumber = port;
}

// 0x0036B314 (name is ours)
__attribute__((noinline)) bool nn::nex::RootTransport::SetNATCheckServer1(const wchar_t* pServerName, unsigned short port1, unsigned short port2)
{
    if (port1 == 0 || port2 == 0) {
        return false;
    }
    InetAddress address(pServerName, 0);
    if (address.GetAddress() == 0) {
        return false;
    }
    wchar_t text[InetAddress::ADDRESS_WIDE_LENGTH];
    ToAddressText(address, text);
    SetNATCheckURL(m_NATCheckURLs[0], text, port1);
    address.m_SockAddr.m_Port = ByteSwap16(port2);
    ToAddressText(address, text);
    SetNATCheckURL(m_NATCheckURLs[1], text, port2);
    return true;
}

// 0x0036B458 (name is ours)
__attribute__((noinline)) bool nn::nex::RootTransport::SetNATCheckServer2(const wchar_t* pServerName, unsigned short port1, unsigned short port2)
{
    if (port1 == 0 || port2 == 0) {
        return false;
    }
    InetAddress address(pServerName, 0);
    if (address.GetAddress() == 0) {
        return false;
    }
    wchar_t text[InetAddress::ADDRESS_WIDE_LENGTH];
    ToAddressText(address, text);
    SetNATCheckURL(m_NATCheckURLs[2], text, port1);
    address.m_SockAddr.m_Port = ByteSwap16(port2);
    ToAddressText(address, text);
    SetNATCheckURL(m_NATCheckURLs[3], text, port2);
    return true;
}

// 0x0036B59C slot 0x3C
void nn::nex::RootTransport::DropPoolPackets()
{
    // nothing to do
}

// 0x0036B5A0 (name is ours)
bool nn::nex::RootTransport::InitializeNATCheckURLs()
{
    if (!m_AreNATCheckURLsReady) {
        if (!SetNATCheckServer1(g_pNATCheckServerName1, NAT_CHECK_PORT_1, NAT_CHECK_PORT_2)) {
            return false;
        }
        if (!SetNATCheckServer2(g_pNATCheckServerName2, NAT_CHECK_PORT_1, NAT_CHECK_PORT_2)) {
            return false;
        }
        StringStream** ppURLs = m_NATCheckURLs.begin();
        m_AreNATCheckURLsReady =
            ppURLs[0]->GetLength() != 0 && ppURLs[1]->GetLength() != 0 && ppURLs[2]->GetLength() != 0 && ppURLs[3]->GetLength() != 0;
    }
    return true;
}

// 0x0036B678 slot 0x38
nn::nex::qResult nn::nex::RootTransport::SendRaw(nn::nex::StationURL* pURL, nn::nex::Buffer* pBuffer)
{
    return qResult(RESULT_NOT_IMPLEMENTED);
}

// 0x0036B694 slot 0x2C
nn::nex::Relay* nn::nex::RootTransport::GetRelay()
{
    return NULL;
}

// 0x0036B69C slot 0x28
nn::nex::Router* nn::nex::RootTransport::GetRouter()
{
    return NULL;
}

// 0x0036B6A4
nn::nex::RootTransport::RootTransport()
    : m_Unknown0x04(LOCK_LEVEL), m_Unknown0x2C(LOCK_LEVEL), m_MaxPacketSize(DEFAULT_MAX_PACKET_SIZE), m_Unknown0x58(0), m_pUnknown0xAC(NULL), m_PortNumber(0),
      m_AreNATCheckURLsReady(false), m_IsRelayAddressResolved(false), m_Unknown0xFE(false), m_RelayServerName(L"")
{
    m_StreamManager.m_pTransport = this;
    m_NATCheckURLs.resize(NAT_CHECK_URL_COUNT, NULL);
    for (int i = 0; i < static_cast<int>(NAT_CHECK_URL_COUNT); i++) {
        m_NATCheckURLs[i] = new StringStream();
    }
    m_pFilterDevice = new (MemoryManager::Allocate(sizeof(VirtualFilterDevice))) VirtualFilterDevice();
}

// 0x0036BCD0 slot 0x00
// 0x0036BCA0 (deleting dtor)
nn::nex::RootTransport::~RootTransport()
{
    for (int i = 0; i < static_cast<int>(NAT_CHECK_URL_COUNT); i++) {
        if (m_NATCheckURLs[i] != NULL) {
            delete m_NATCheckURLs[i];
        }
    }
    if (m_pFilterDevice != NULL) {
        m_pFilterDevice->~VirtualFilterDevice();
        MemoryManager::Free(m_pFilterDevice);
    }
}

// 0x0072A99C | fefates:callgraph [tier C]
nn::nex::NATProperties nn::nex::RootTransport::GetNATProperties() const
{
    return m_NATProperties;
}

} // namespace nex
} // namespace nn
