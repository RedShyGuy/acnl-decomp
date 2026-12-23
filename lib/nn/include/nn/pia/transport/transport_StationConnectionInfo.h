#pragma once

#include "decomp.h"
#include "nn/Result.h"
#include "nn/pia/common/common_RootObject.h"
#include "nn/pia/transport/transport_StationLocation.h"
#include "nn/pia/common/common_Api.h"

namespace nn {
namespace pia {
namespace transport {
// RTTI N2nn3pia9transport21StationConnectionInfoE @ 0x008D0248
// vtable 0x00901F5C (vptr 0x00901F64), offset_to_top 0, 9 entries
//
// The locations of both ends of a connection to a station: the public one and the one in the
// local network (the order is a guess from the use in the connection jobs). Besides the
// current format there is an older, packed one (slots 0x14 to 0x1C). The member names and the
// names of the slots 0x14 to 0x1C and of SetStationConnectionInfo are ours.
class StationConnectionInfo : public ::nn::pia::common::RootObject
{
public:
    // the size of the older format: both internet addresses (6 bytes each), both extension ids
    // and 16 bytes per location
    static const u32 LEGACY_SERIALIZED_SIZE = 48;

    StationConnectionInfo(); // 0x0045B7C4 | fefates:bytes [tier B]
    StationConnectionInfo(const nn::pia::transport::StationConnectionInfo& rhs); // 0x0045B780 | fefates:bytes [tier B]
    virtual ~StationConnectionInfo(); // 0x0045B810 slot 0x00 | fefates:callgraph
    // 0x0045B7E8 slot 0x04 (deleting dtor)
    virtual u32 GetSerializedSize() const; // 0x00736228 slot 0x08 | fefates:bytes
    virtual nn::Result Serialize(unsigned char* pBuffer, unsigned int* pSize, unsigned int bufferSize) const; // 0x00736428 slot 0x0C | fefates:bytes
    virtual nn::Result Deserialize(const unsigned char* pBuffer); // 0x0045B518 slot 0x10 | fefates:bytes
    // the buffer size the older format asks for (more than it writes)
    virtual u32 GetLegacySerializedSize() const { return 100; } // 0x0073641C slot 0x14 (name is ours)
    // 0x0073624C slot 0x18 (name is ours)
    virtual nn::Result SerializeLegacy(unsigned char* pBuffer, unsigned int* pSize, unsigned int bufferSize) const
    {
        if (!common::IsValidPointer(pBuffer) || !common::IsValidPointer(pSize)) {
            return common::RESULT_INVALID_ARGUMENT;
        }
        if (bufferSize < GetLegacySerializedSize()) {
            return common::RESULT_BUFFER_IS_FULL;
        }
        u8* p = pBuffer;
        u32 size;
        nn::Result result = m_PublicLocation.m_StationAddress.m_InetAddress.Serialize(p, &size, common::InetAddress::SERIALIZED_SIZE);
        p += common::InetAddress::SERIALIZED_SIZE;
        if (result.IsFailure()) {
            return result;
        }
        result = m_PrivateLocation.m_StationAddress.m_InetAddress.Serialize(p, &size, common::InetAddress::SERIALIZED_SIZE);
        p += common::InetAddress::SERIALIZED_SIZE;
        if (result.IsFailure()) {
            return result;
        }
        common::serializeU16(p, m_PublicLocation.m_StationAddress.m_ExtensionId);
        p += sizeof(u16);
        common::serializeU16(p, m_PrivateLocation.m_StationAddress.m_ExtensionId);
        p += sizeof(u16);
        // the locations, packed (see StationLocation)
        common::serializeU32(p, m_PublicLocation.m_PrincipalId);
        p += sizeof(u32);
        common::serializeU32(p, m_PublicLocation.m_Type);
        p += sizeof(u32);
        common::serializeU32(p, (m_PublicLocation.m_ConnectionId & 0x3FFFFF) | ((m_PublicLocation.m_UrlType & 3) << 22) |
                                    (m_PublicLocation.m_StreamId << 24));
        common::serializeU32(p + sizeof(u32), (m_PublicLocation.m_StationKey & 0x3FFFFF) | ((m_PublicLocation.m_NatMapping & 3) << 24) |
                                                  ((m_PublicLocation.m_NatFiltering & 3) << 26) | (m_PublicLocation.m_StreamType << 28));
        p += 2 * sizeof(u32);
        common::serializeU32(p, m_PrivateLocation.m_PrincipalId);
        p += sizeof(u32);
        common::serializeU32(p, m_PrivateLocation.m_Type);
        p += sizeof(u32);
        common::serializeU32(p, (m_PrivateLocation.m_ConnectionId & 0x3FFFFF) | ((m_PrivateLocation.m_UrlType & 3) << 22) |
                                    (m_PrivateLocation.m_StreamId << 24));
        common::serializeU32(p + sizeof(u32), (m_PrivateLocation.m_StationKey & 0x3FFFFF) | ((m_PrivateLocation.m_NatMapping & 3) << 24) |
                                                  ((m_PrivateLocation.m_NatFiltering & 3) << 26) | (m_PrivateLocation.m_StreamType << 28));
        *pSize = LEGACY_SERIALIZED_SIZE;
        return nn::Result();
    }
    virtual nn::Result DeserializeLegacy(const unsigned char* pBuffer); // 0x0045B590 slot 0x1C (name is ours)
    // 0x00736424 slot 0x20
    virtual void Trace(u64 flag) const
    {
        // empty (in the original too)
    }

    void SetStationConnectionInfo(const nn::pia::transport::StationConnectionInfo& rhs); // 0x00451234 (name is ours)
    StationConnectionInfo& operator=(const nn::pia::transport::StationConnectionInfo& rhs); // 0x0045B834 | fefates:bytes [tier B]
    bool operator==(const nn::pia::transport::StationConnectionInfo& rhs) const; // 0x00736508 | fefates:bytes [tier B]

    StationLocation m_PublicLocation;  // 0x04
    StationLocation m_PrivateLocation; // 0x2C
};
ASSERT_SIZE(StationConnectionInfo, 0x54);
} // namespace transport
} // namespace pia
} // namespace nn
