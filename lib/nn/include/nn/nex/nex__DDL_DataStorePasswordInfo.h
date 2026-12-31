#pragma once

#include "decomp.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_RootObject.h"

namespace nn {
namespace nex {
// The DDL part of DataStorePasswordInfo (DataStore). The member names are from the DDL declarations in the binary.
// RTTI N2nn3nex26_DDL_DataStorePasswordInfoE @ 0x008CEFB8
// vtable 0x008FEE80 (vptr 0x008FEE88), offset_to_top 0, 2 entries
class _DDL_DataStorePasswordInfo : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_DataStorePasswordInfo() : m_StructureVersion(0) {}
    // 0x003BBCE4 (deleting dtor)
    virtual ~_DDL_DataStorePasswordInfo() {} // 0x003BBCE8 slot 0x00

    // (inline)
    static inline void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePasswordInfo& data)
    {
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 start = 0;
        if (!isWithoutHeader) {
            DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
            start = pMessage->m_pBuffer->m_ContentSize;
            _Type_uint32::Add(pMessage, 0);
        }
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_AccessPassword), sizeof(u64));
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_UpdatePassword), sizeof(u64));
        if (!isWithoutHeader) {
            u32 end = pMessage->m_pBuffer->m_ContentSize;
            pMessage->SetLength(start);
            _Type_uint32::Add(pMessage, end - start - sizeof(u32));
            pMessage->SetLength(end);
        }
    }
    // (inline)
    static void Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStorePasswordInfo* pData); // 0x003BBC00

    u8 m_StructureVersion; // 0x04
    u64 m_DataId; // 0x08
    u64 m_AccessPassword; // 0x10
    u64 m_UpdatePassword; // 0x18
};
ASSERT_OFFSET(_DDL_DataStorePasswordInfo, m_UpdatePassword, 0x18);
ASSERT_SIZE(_DDL_DataStorePasswordInfo, 0x20);
} // namespace nex
} // namespace nn
