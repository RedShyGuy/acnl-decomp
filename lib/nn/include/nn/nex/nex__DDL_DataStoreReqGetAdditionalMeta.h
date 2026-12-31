#pragma once

#include "decomp.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_qBuffer.h"
#include "nn/nex/_Type_qBuffer/_Type_qBuffer_Api.h"

namespace nn {
namespace nex {
// The DDL part of DataStoreReqGetAdditionalMeta (DataStore). The member names are from the DDL declarations in the binary.
// RTTI N2nn3nex34_DDL_DataStoreReqGetAdditionalMetaE @ 0x008CF370
// vtable 0x008FF714 (vptr 0x008FF71C), offset_to_top 0, 2 entries
class _DDL_DataStoreReqGetAdditionalMeta : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_DataStoreReqGetAdditionalMeta() : m_StructureVersion(0), m_MetaBinary(0, 0) {}
    // 0x003CB948 (deleting dtor)
    virtual ~_DDL_DataStoreReqGetAdditionalMeta() {} // 0x003CB968 slot 0x00

    // (inline)
    static inline void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreReqGetAdditionalMeta& data)
    {
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 start = 0;
        if (!isWithoutHeader) {
            DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
            start = pMessage->m_pBuffer->m_ContentSize;
            _Type_uint32::Add(pMessage, 0);
        }
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_OwnerId), sizeof(u32));
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataType), sizeof(u16));
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Version), sizeof(u16));
        _Type_qBuffer::Add(pMessage, data.m_MetaBinary);
        if (!isWithoutHeader) {
            u32 end = pMessage->m_pBuffer->m_ContentSize;
            pMessage->SetLength(start);
            _Type_uint32::Add(pMessage, end - start - sizeof(u32));
            pMessage->SetLength(end);
        }
    }
    // (inline)
    static inline void Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStoreReqGetAdditionalMeta* pData)
    {
        pData->m_StructureVersion = 0;
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 size = 0;
        if (!isWithoutHeader) {
            pMessage->ExtractPrimitive(&pData->m_StructureVersion);
            if (pMessage->m_IsError) {
                return;
            }
            pMessage->ExtractPrimitive(&size);
            if (pMessage->m_IsError) {
                return;
            }
        }
        u32 start = pMessage->m_Position;
        if (pMessage->m_IsError) {
            return;
        }
        pMessage->ExtractPrimitive(&pData->m_OwnerId);
        if (pMessage->m_IsError) {
            return;
        }
        pMessage->ExtractPrimitive(&pData->m_DataType);
        if (pMessage->m_IsError) {
            return;
        }
        pMessage->ExtractPrimitive(&pData->m_Version);
        if (pMessage->m_IsError) {
            return;
        }
        _Type_qBuffer::Extract(pMessage, &pData->m_MetaBinary);
        if (pMessage->m_IsError) {
            return;
        }
        if (!isWithoutHeader) {
            DDLStructure::EndExtract(pMessage, start, size);
        }
    }

    u8 m_StructureVersion; // 0x04
    u32 m_OwnerId; // 0x08
    u16 m_DataType; // 0x0C
    u16 m_Version; // 0x0E
    qBuffer m_MetaBinary; // 0x10
};
ASSERT_OFFSET(_DDL_DataStoreReqGetAdditionalMeta, m_MetaBinary, 0x10);
ASSERT_SIZE(_DDL_DataStoreReqGetAdditionalMeta, 0x30);
} // namespace nex
} // namespace nn
