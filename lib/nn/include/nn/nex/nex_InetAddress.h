#pragma once

#include "decomp.h"
#include "byteswap.h"
#include <string.h>
#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/nex_StringConversion.h"
#include "nn/socket/socket_Api.h"
#include "nn/socket/socket_Types.h"

namespace nn {
namespace nex {
// An IPv4 address and port, kept as a socket address (network byte order). The names of the
// members are ours.
// RTTI N2nn3nex11InetAddressE @ 0x008CE018
// vtable 0x008FC2AC (vptr 0x008FC2B4), offset_to_top 0, 2 entries
class InetAddress : public ::nn::nex::RootObject
{
public:
    // the sizes of the text forms of an address
    static const u32 ADDRESS_LENGTH = 20;
    static const u32 ADDRESS_WIDE_LENGTH = 128;

    // the socket address (like sockaddr_in, with more room behind it)
    struct SockAddr
    {
        u8 m_Length;           // 0x00
        u8 m_Family;           // 0x01
        u16 m_Port;            // 0x02 (network byte order)
        u32 m_Address;         // 0x04 (network byte order)
        u8 m_Unknown0x08[20];  // 0x08
    };

    InetAddress(); // 0x003578CC | mk7dlp:bytes [tier A]
    InetAddress(unsigned int address, unsigned short port); // 0x0035789C | mk7dlp:bytes [tier A]
    // (inline) a dotted address (see SetAddress) and the port
    InetAddress(const wchar_t* pAddress, unsigned short port)
    {
        Clear();
        SetAddress(pAddress);
        m_SockAddr.m_Port = ByteSwap16(port);
    }
    InetAddress(const nn::nex::InetAddress& other); // 0x0035787C | mk7dlp:bytes [tier A]
    virtual ~InetAddress(); // 0x00357908 slot 0x00
    // 0x003578F0 slot 0x04 (deleting dtor)
    nn::nex::InetAddress& operator=(const nn::nex::InetAddress& other); // 0x0035790C | mk7dlp:bytes [tier A]

    // a dotted address, "255.255.255.255", "localhost" or (if s_ResolvesHostNames) a host name
    bool SetAddress(const wchar_t* pAddress); // 0x003576F8 | mk7dlp:callgraph [tier A]
    void SetAddress(unsigned int address); // 0x0035783C | fefates:callgraph [tier C]
    void SetPortNumber(unsigned short port); // 0x00357870 | fefates:callseq-callee [tier C]
    // (inline in the original, with copies out of line)
    u32 GetAddress() const; // 0x0072A11C | fefates:callgraph [tier C]
    nn::nex::String GetAddressStr() const; // 0x0072A128 | fefates:bytes [tier B]
    u16 GetPortNumber() const; // 0x0072A180 | fefates:callgraph [tier C]
    // "address:port"
    void ToStr(wchar_t* pString) const; // 0x0072A18C | fefates:bytes [tier B]
    // (inline) the order of the maps: the address, then the port (signed, in network byte order)
    bool operator<(const InetAddress& other) const { return GetKey() < other.GetKey(); }
    s64 GetKey() const { return static_cast<s64>((static_cast<u64>(m_SockAddr.m_Address) << 32) | m_SockAddr.m_Port); }
    // (inline) the same address and port
    bool IsSame(const InetAddress& other) const { return m_SockAddr.m_Address == other.m_SockAddr.m_Address && m_SockAddr.m_Port == other.m_SockAddr.m_Port; }
    // (inline; the comparison of std::list::remove)
    bool operator==(const InetAddress& other) const { return IsSame(other); }

    // (inline; the name is ours) the dotted address as size characters to pText
    void GetAddressText(wchar_t* pText, u32 size) const
    {
        char text[ADDRESS_LENGTH];
        nn::socket::InetNtoP(nn::socket::AF_INET, &m_SockAddr.m_Address, text, ADDRESS_LENGTH);
        StringConversion::Char8_2T(text, pText, size);
    }

    // (inline; the name is ours) no address and port
    void Clear()
    {
        // the header and the address, not the room behind them
        memset(&m_SockAddr, 0, 8);
        m_SockAddr.m_Family = 2;
    }

    SockAddr m_SockAddr; // 0x04

    // SetAddress looks up host names (name is ours)
    static bool s_ResolvesHostNames;
};
ASSERT_SIZE(InetAddress, 0x20);
} // namespace nex
} // namespace nn
