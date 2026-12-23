#include "nn/nex/nex_StationURL.h"
#include "byteswap.h"
#include "nn/nex/nex_MemoryManager.h"
#include "nn/nex/nex_StringConversion.h"
#include "nn/nex/nex_ResultCodes.h"
#include "nn/nex/nex_InetAddress.h"
#include "nn/socket/socket_Api.h"
#include "nn/socket/socket_Types.h"
#include <string.h>
#include <wchar.h>

namespace nn {
namespace nex {
namespace {
// the room that Format needs for an address
const u32 ADDRESS_ROOM = 32;
const u32 URL_TYPE_LENGTH = 64;
} // namespace

const wchar_t StationURL::KEY_ADDRESS[] = L"address";
const wchar_t StationURL::KEY_PORT[] = L"port";
const wchar_t StationURL::KEY_STREAM_TYPE[] = L"stream";
const wchar_t StationURL::KEY_STREAM_ID[] = L"sid";
const wchar_t StationURL::KEY_TYPE[] = L"type";
const wchar_t StationURL::KEY_PRINCIPAL_ID[] = L"PID";
const wchar_t StationURL::KEY_CONNECTION_ID[] = L"CID";
const wchar_t StationURL::KEY_RV_CONNECTION_ID[] = L"RVCID";
const wchar_t StationURL::KEY_NAT_MAPPING[] = L"natm";
const wchar_t StationURL::KEY_NAT_FILTERING[] = L"natf";
const wchar_t StationURL::KEY_UPNP_SUPPORT[] = L"upnp";
const wchar_t StationURL::KEY_NAT_PMP_SUPPORT[] = L"pmp";
const wchar_t StationURL::KEY_PROBE_REQUEST_INITIATION[] = L"probeinit";
const wchar_t StationURL::KEY_PROBE_REQUEST_ID[] = L"PRID";
const wchar_t StationURL::KEY_RELAY[] = L"R";
const wchar_t StationURL::KEY_RELAY_ADDRESS[] = L"Ra";
const wchar_t StationURL::KEY_RELAY_PORT[] = L"Rp";
const wchar_t StationURL::KEY_RELAY_SERVER_ADDRESS[] = L"Rsa";
const wchar_t StationURL::KEY_RELAY_SERVER_PORT[] = L"Rsp";
const wchar_t StationURL::KEY_PLATFORM_TYPE[] = L"Pl";
const wchar_t StationURL::KEY_FAST_PROBE_RESPONSE[] = L"fastproberesponse";
const wchar_t StationURL::KEY_NODE_ID[] = L"NodeId";

// 0x00355224 | mk7dlp:bytes [tier A]
void nn::nex::StationURL::SetURLType(nn::nex::StationURL::URLType type)
{
    ValidateData();
    m_URLType = type;
    m_IsFormatted = false;
}

// 0x0035524C | fefates:bytes [tier B]
bool nn::nex::StationURL::ParseParams(wchar_t* pParams, bool isExtended)
{
    bool isLast = false;
    while (true) {
        wchar_t* pEnd = wcsstr(pParams, L";");
        if (pEnd == NULL) {
            isLast = true;
            pEnd = pParams + wcslen(pParams);
            if (pParams == pEnd) {
                return true;
            }
        }
        if (pParams == pEnd) {
            return false;
        }
        wchar_t* pKey = pParams;
        *pEnd = L'\0';
        bool isValid;
        wchar_t* pEqual = wcsstr(pParams, L"=");
        if (pEqual == NULL || pKey == pEqual || pEqual[1] == L'\0' || wcsstr(pEqual + 1, L"=") != NULL) {
            isValid = false;
        } else {
            isValid = true;
            *pEqual = L'\0';
            wchar_t* pValue = pEqual + 1;
            if (isExtended) {
                String key(pKey);
                String value(pValue);
                ValidateData();
                m_ExtendedParams[key] = value;
                m_IsFormatted = false;
            } else if (wcscmp(pKey, KEY_ADDRESS) == 0) {
                ValidateData();
                m_IsFormatted = false;
                isValid = m_pAddress->SetAddress(pValue);
            } else if (wcscmp(pKey, KEY_PORT) == 0) {
                u16 port = wcstoul(pValue, NULL, 10);
                ValidateData();
                m_pAddress->m_SockAddr.m_Port = ByteSwap16(port);
                m_IsFormatted = false;
            } else {
                String key(pKey);
                String value(pValue);
                ValidateData();
                m_StringParams[key] = value;
                m_IsFormatted = false;
            }
            *pEqual = L'=';
        }
        if (!isLast) {
            *pEnd = L';';
        }
        if (!isValid) {
            return false;
        }
        if (isLast) {
            return true;
        }
        pParams = pEnd + 1;
    }
}

// 0x003554E4 (name is ours)
void nn::nex::StationURL::SetStreamID(unsigned int id)
{
    SetParamValue(KEY_STREAM_ID, id);
}

// 0x0035550C (name is ours)
void nn::nex::StationURL::SetNATMapping(unsigned int mapping)
{
    SetParamValue(KEY_NAT_MAPPING, mapping);
}

// 0x00355534 | fefates:bytes-fuzzy [tier B]
nn::nex::qResult nn::nex::StationURL::SetParamValue(const wchar_t* pKey, unsigned int value)
{
    ValidateData();
    m_StringParams.erase(String(pKey));
    m_Params[String(pKey)] = value;
    m_IsFormatted = false;
    return qResult(RESULT_SUCCESS);
}

// 0x00355754 | fefates:bytes [tier B]
void nn::nex::StationURL::SetPortNumber(unsigned short port)
{
    ValidateData();
    m_pAddress->m_SockAddr.m_Port = ByteSwap16(port);
    m_IsFormatted = false;
}

// 0x0035577C (name is ours)
void nn::nex::StationURL::SetStreamType(unsigned int type)
{
    SetParamValue(KEY_STREAM_TYPE, type);
}

// 0x003557A4 | mk7dlp:callseq-callee [tier A]
bool nn::nex::StationURL::SetInetAddress(const nn::nex::InetAddress* pAddress)
{
    ValidateData();
    m_pAddress->m_SockAddr = pAddress->m_SockAddr;
    m_IsFormatted = false;
    return true;
}

// 0x003557E4 (name is ours)
void nn::nex::StationURL::SetPrincipalID(unsigned int id)
{
    SetParamValue(KEY_PRINCIPAL_ID, id);
}

// 0x0035580C (name is ours)
void nn::nex::StationURL::SetUPnPSupport(unsigned int isSupported)
{
    SetParamValue(KEY_UPNP_SUPPORT, isSupported);
}

// 0x00355834 | fefates:callgraph [tier C]
void nn::nex::StationURL::SetConnectionID(unsigned int id)
{
    SetParamValue(KEY_CONNECTION_ID, id);
}

// 0x0035585C (name is ours)
void nn::nex::StationURL::SetNATFiltering(unsigned int filtering)
{
    SetParamValue(KEY_NAT_FILTERING, filtering);
}

// 0x00355884 | fefates:bytes [tier B]
void nn::nex::StationURL::SetPlatformType()
{
    SetParamValue(KEY_PLATFORM_TYPE, 1);
}

// 0x003558AC (name is ours)
void nn::nex::StationURL::SetNatPMPSupport(unsigned int isSupported)
{
    SetParamValue(KEY_NAT_PMP_SUPPORT, isSupported);
}

// 0x003558D4 (name is ours)
void nn::nex::StationURL::SetRVConnectionID(unsigned int id)
{
    SetParamValue(KEY_RV_CONNECTION_ID, id);
}

// 0x003558FC | fefates:bytes [tier B]
void nn::nex::StationURL::SetRelayServerAddress(const nn::nex::String& address)
{
    m_StringParams.erase(String(KEY_RELAY_SERVER_ADDRESS));
    m_StringParams[String(KEY_RELAY_SERVER_ADDRESS)] = address;
}

// 0x00355978 (name is ours)
void nn::nex::StationURL::SetProbeRequestInitiation(bool isInitiation)
{
    SetParamValue(KEY_PROBE_REQUEST_INITIATION, isInitiation);
}

// 0x003559A0 | fefates:bytes [tier B]
void nn::nex::StationURL::Copy(const nn::nex::StationURL& other)
{
    if (other.m_IsFormatted) {
        SetURL(other.m_pURL);
        m_IsFormatted = true;
    } else {
        SetURL(NULL);
    }
    if (other.m_IsParsed) {
        m_pAddress->m_SockAddr = other.m_pAddress->m_SockAddr;
        m_URLType = other.m_URLType;
        m_Params = other.m_Params;
        m_StringParams = other.m_StringParams;
        m_ExtendedParams = other.m_ExtendedParams;
        m_IsParsed = true;
    }
    m_IsValid = other.m_IsValid;
}

// 0x00355C54 | mk7dlp:callgraph [tier A]
void nn::nex::StationURL::Parse()
{
    m_IsParsed = true;
    *reinterpret_cast<u32*>(&m_pAddress->m_SockAddr) = 0;
    m_pAddress->m_SockAddr.m_Address = 0;
    m_pAddress->m_SockAddr.m_Family = nn::socket::AF_INET;
    m_Params.clear();
    m_StringParams.clear();
    m_ExtendedParams.clear();
    wchar_t type[URL_TYPE_LENGTH];
    qResult result = GetURLType(type, URL_TYPE_LENGTH);
    URLType urlType = URL_TYPE_UNKNOWN;
    if (result.m_Code >= 0) {
        if (wcscmp(type, L"prudp") == 0) {
            urlType = URL_TYPE_PRUDP;
        } else if (wcscmp(type, L"prudps") == 0) {
            urlType = URL_TYPE_PRUDPS;
        } else if (wcscmp(type, L"udp") == 0) {
            urlType = URL_TYPE_UDP;
        }
    }
    m_URLType = urlType;
    if (urlType == URL_TYPE_UNKNOWN) {
        return;
    }
    wchar_t* pParams = wcsstr(m_pURL, L":/") + wcslen(L":/");
    wchar_t* pHash = wcsstr(pParams, L"#");
    if (pHash != NULL) {
        if (wcsstr(pHash + 1, L"#") != NULL) {
            return;
        }
        *pHash = L'\0';
        bool isValid = ParseParams(pParams, false);
        *pHash = L'#';
        if (!isValid || !ParseParams(pHash + 1, true)) {
            return;
        }
    } else if (!ParseParams(pParams, false)) {
        return;
    }
    m_IsValid = true;
    m_IsFormatted = true;
}

// 0x00355E38 | mk7dlp:callgraph [tier A]
void nn::nex::StationURL::Format()
{
    wchar_t buffer[URL_LENGTH];
    int length = 0;
    switch (m_URLType) {
    case URL_TYPE_PRUDP:
        length = swprintf(buffer, URL_LENGTH, L"prudp:/");
        break;
    case URL_TYPE_PRUDPS:
        length = swprintf(buffer, URL_LENGTH, L"prudps:/");
        break;
    case URL_TYPE_UDP:
        length = swprintf(buffer, URL_LENGTH, L"udp:/");
        break;
    default:
        break;
    }
    bool hasParams = false;
    if (m_pAddress->GetAddress() != 0) {
        int end = length + swprintf(buffer + length, URL_LENGTH, L"%ls%ls", KEY_ADDRESS, L"=");
        u32 room = URL_LENGTH - end;
        wchar_t* pAddress = buffer + end;
        if (room >= ADDRESS_ROOM) {
            char text[InetAddress::ADDRESS_LENGTH];
            nn::socket::InetNtoP(nn::socket::AF_INET, &m_pAddress->m_SockAddr.m_Address, text, InetAddress::ADDRESS_LENGTH);
            StringConversion::Char8_2T(text, pAddress, room);
        }
        length = wcslen(pAddress) + end;
        hasParams = true;
    }
    if (m_pAddress->GetPortNumber() != 0) {
        if (hasParams) {
            length += swprintf(buffer + length, URL_LENGTH, L";");
        }
        length += swprintf(buffer + length, URL_LENGTH, L"%ls%ls%u", KEY_PORT, L"=", m_pAddress->GetPortNumber());
        hasParams = true;
    }
    // the string and the numeric parameters in the order of their keys
    qMap<String, String>::iterator itString = m_StringParams.begin();
    qMap<String, u32>::iterator itNumber = m_Params.begin();
    while (itString != m_StringParams.end() || itNumber != m_Params.end()) {
        if (hasParams) {
            length += swprintf(buffer + length, URL_LENGTH, L";");
        }
        if (itString != m_StringParams.end() && (itNumber == m_Params.end() || itString->first < itNumber->first)) {
            const wchar_t* pKey = itString->first.m_pString;
            const wchar_t* pValue = itString->second.m_pString;
            ++itString;
            if (pValue != NULL) {
                length += swprintf(buffer + length, URL_LENGTH, L"%ls%ls%ls", pKey, L"=", pValue);
            } else {
                length += swprintf(buffer + length, URL_LENGTH, L"%ls%ls%u", pKey, L"=", 0u);
            }
        } else {
            const wchar_t* pKey = itNumber->first.m_pString;
            u32 value = itNumber->second;
            ++itNumber;
            length += swprintf(buffer + length, URL_LENGTH, L"%ls%ls%u", pKey, L"=", value);
        }
        hasParams = true;
    }
    if (m_ExtendedParams.size() != 0) {
        length += swprintf(buffer + length, URL_LENGTH, L"#");
        qMap<String, String>::iterator it = m_ExtendedParams.begin();
        while (it != m_ExtendedParams.end()) {
            length += swprintf(buffer + length, URL_LENGTH, L"%ls%ls%ls", it->first.m_pString, L"=", it->second.m_pString);
            ++it;
            if (it != m_ExtendedParams.end()) {
                length += swprintf(buffer + length, URL_LENGTH, L";");
            }
        }
    }
    SetURL(buffer);
    m_IsValid = true;
    m_IsParsed = true;
}

// 0x00356344 | mk7dlp:callgraph [tier A]
void nn::nex::StationURL::SetURL(const wchar_t* pURL)
{
    if (m_pURL != NULL) {
        DeleteArray(m_pURL);
        m_pURL = NULL;
        m_IsFormatted = false;
    }
    if (pURL != NULL) {
        u32 length = wcslen(pURL) + 1;
        m_pURL = NewArray<wchar_t>(length);
        wcsncpy(m_pURL, pURL, length);
        m_pURL[length - 1] = L'\0';
        m_IsFormatted = true;
        m_IsParsed = false;
        m_IsValid = false;
    }
}

// 0x003563EC (name is ours)
void nn::nex::StationURL::SetType(unsigned int type)
{
    SetParamValue(KEY_TYPE, type);
}

// 0x00356414 | fefates:bytes [tier B]
nn::nex::StationURL::StationURL(const wchar_t* pURL) : m_pURL(NULL), m_IsParsed(false), m_IsFormatted(true), m_IsValid(false)
{
    m_pAddress = new InetAddress();
    SetURL(pURL);
}

// 0x0035649C | mk7dlp:callseq-callee [tier A]
nn::nex::StationURL::StationURL(const nn::nex::StationURL& other) : m_pURL(NULL), m_IsParsed(true), m_IsFormatted(false), m_IsValid(false)
{
    m_pAddress = new InetAddress();
    Copy(other);
}

// 0x00356524 | mk7dlp:callseq-callee [tier A]
nn::nex::StationURL::StationURL() : m_pURL(NULL), m_IsParsed(true), m_IsFormatted(false), m_IsValid(true)
{
    m_pAddress = new InetAddress();
    SetURLType(URL_TYPE_PRUDP);
}

// 0x003565E8 | mk7dlp:callseq-callee [tier A]
// 0x003565B8 (deleting dtor)
nn::nex::StationURL::~StationURL()
{
    SetURL(NULL);
    delete m_pAddress;
}

// 0x0035684C | mk7dlp:bytes [tier A]
nn::nex::StationURL& nn::nex::StationURL::operator=(const nn::nex::String& url)
{
    SetURL(url.m_pString);
    return *this;
}

// 0x00356864 (name is ours)
nn::nex::StationURL& nn::nex::StationURL::operator=(const nn::nex::StationURL& other)
{
    Copy(other);
    return *this;
}

// 0x00729A88 | mk7dlp:callseq-callee [tier A]
nn::nex::String nn::nex::StationURL::GetAddress() const
{
    wchar_t address[InetAddress::ADDRESS_WIDE_LENGTH];
    address[0] = L'\0';
    ValidateData();
    if (m_pAddress->GetAddress() != 0) {
        char text[InetAddress::ADDRESS_LENGTH];
        nn::socket::InetNtoP(nn::socket::AF_INET, &m_pAddress->m_SockAddr.m_Address, text, InetAddress::ADDRESS_LENGTH);
        StringConversion::Char8_2T(text, address, InetAddress::ADDRESS_WIDE_LENGTH);
    }
    return String(address);
}

// 0x00729B10 | fefates:callgraph [tier C]
nn::nex::qResult nn::nex::StationURL::GetURLType(wchar_t* pType, unsigned int size) const
{
    if (m_pURL == NULL) {
        return qResult(RESULT_REQUEST_FAILED);
    }
    if (pType == NULL) {
        return qResult(RESULT_INVALID_ARGUMENT);
    }
    const wchar_t* pSeparator = wcsstr(m_pURL, L":/");
    if (pSeparator == NULL || pSeparator == m_pURL) {
        return qResult(RESULT_INVALID_URL);
    }
    u32 length = pSeparator - m_pURL;
    for (u32 i = 0; i < length; i++) {
        wchar_t c = m_pURL[i];
        if (!((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'-' || c == L'_')) {
            return qResult(RESULT_INVALID_URL);
        }
    }
    if (length + 1 > size) {
        return qResult(RESULT_BUFFER_TOO_SMALL);
    }
    memcpy(pType, m_pURL, length * sizeof(wchar_t));
    pType[length] = L'\0';
    return qResult(RESULT_SUCCESS);
}

// 0x00729C20 | mk7dlp:bytes [tier A]
u8 nn::nex::StationURL::GetURLType() const
{
    ValidateData();
    return m_URLType;
}

// 0x00729C3C | mk7dlp:callseq-callee [tier A]
u8 nn::nex::StationURL::GetStreamID() const
{
    return GetParamValue(KEY_STREAM_ID, 0);
}

// 0x00729C58 | mk7dlp:bytes [tier A]
void nn::nex::StationURL::ValidateData() const
{
    if (!m_IsParsed) {
        const_cast<StationURL*>(this)->Parse();
    }
}

// 0x00729C6C | fefates:callgraph [tier C]
u8 nn::nex::StationURL::GetNATMapping() const
{
    return GetParamValue(KEY_NAT_MAPPING, 0);
}

// 0x00729C88 | mk7dlp:callseq [tier A]
u32 nn::nex::StationURL::GetParamValue(const wchar_t* pKey, unsigned int defaultValue) const
{
    ValidateData();
    qMap<String, u32>::iterator it = m_Params.find(String(pKey));
    if (it != m_Params.end()) {
        return it->second;
    }
    qMap<String, String>::iterator itString = m_StringParams.find(String(pKey));
    if (itString == m_StringParams.end()) {
        return defaultValue;
    }
    u32 value = wcstoul(itString->second.m_pString, NULL, 10);
    // (the converted value is kept as a numeric parameter)
    const_cast<StationURL*>(this)->SetParamValue(pKey, value);
    return value;
}

// 0x00729E14 | fefates:callgraph [tier C]
u8 nn::nex::StationURL::GetStreamType() const
{
    return GetParamValue(KEY_STREAM_TYPE, 0);
}

// 0x00729E30 | mk7dlp:bytes [tier A]
const nn::nex::InetAddress* nn::nex::StationURL::GetInetAddress() const
{
    ValidateData();
    return m_pAddress;
}

// 0x00729E4C | mk7dlp:callseq-callee [tier A]
u32 nn::nex::StationURL::GetPrincipalID() const
{
    return GetParamValue(KEY_PRINCIPAL_ID, 0);
}

// 0x00729E5C | mk7dlp:callseq-callee [tier A]
u32 nn::nex::StationURL::GetConnectionID() const
{
    return GetParamValue(KEY_CONNECTION_ID, 0);
}

// 0x00729E6C | fefates:callgraph [tier C]
u8 nn::nex::StationURL::GetNATFiltering() const
{
    return GetParamValue(KEY_NAT_FILTERING, 0);
}

// 0x00729E88 (name is ours)
nn::nex::String nn::nex::StationURL::GetRelayAddress() const
{
    qMap<String, String>::iterator it = m_StringParams.find(String(KEY_RELAY_ADDRESS));
    if (it != m_StringParams.end()) {
        return String(it->second.m_pString);
    }
    return String(L"");
}

// 0x00729F5C | fefates:callgraph [tier C]
u32 nn::nex::StationURL::GetRVConnectionID() const
{
    return GetParamValue(KEY_RV_CONNECTION_ID, 0);
}

// 0x00729F6C (name is ours)
nn::nex::String nn::nex::StationURL::GetRelayServerAddress() const
{
    qMap<String, String>::iterator it = m_StringParams.find(String(KEY_RELAY_SERVER_ADDRESS));
    if (it != m_StringParams.end()) {
        return String(it->second.m_pString);
    }
    return String(L"");
}

// 0x0072A040 | fefates:bytes [tier B]
bool nn::nex::StationURL::GetProbeRequestInitiation() const
{
    return GetParamValue(KEY_PROBE_REQUEST_INITIATION, 0) != 0;
}

// 0x0072A060 | mk7dlp:bytes [tier A]
const wchar_t* nn::nex::StationURL::GetURL() const
{
    if (!m_IsFormatted) {
        const_cast<StationURL*>(this)->Format();
    }
    return m_pURL;
}

// 0x0072A07C | fefates:callgraph [tier C]
u32 nn::nex::StationURL::GetType() const
{
    return GetParamValue(KEY_TYPE, 0);
}

// 0x0072A08C | fefates:bytes [tier B]
bool nn::nex::StationURL::operator!=(const nn::nex::StationURL& other) const
{
    const wchar_t* pOther = other.GetURL();
    return wcscmp(GetURL(), pOther) != 0;
}

} // namespace nex
} // namespace nn

