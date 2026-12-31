#pragma once

#include "decomp.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_DataStoreKeyValue.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"

namespace nn {
namespace nex {
// The DDL part of DataStoreReqGetInfoV1 (DataStore). The member names are from the DDL declarations in the binary.
// RTTI N2nn3nex26_DDL_DataStoreReqGetInfoV1E @ 0x008CEFD0
// vtable 0x008FEE90 (vptr 0x008FEE98), offset_to_top 0, 2 entries
class _DDL_DataStoreReqGetInfoV1 : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_DataStoreReqGetInfoV1() : m_StructureVersion(0), m_RequestHeaders(0), m_RootCaCert(0) {}
    // 0x003BBDC4 (deleting dtor)
    virtual ~_DDL_DataStoreReqGetInfoV1() {} // 0x003BBDFC slot 0x00

    // (inline)
    static inline void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreReqGetInfoV1& data)
    {
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 start = 0;
        if (!isWithoutHeader) {
            DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
            start = pMessage->m_pBuffer->m_ContentSize;
            _Type_uint32::Add(pMessage, 0);
        }
        _Type_string::Add(pMessage, data.m_Url);
        _Type_qvector<DDLClassMetaType<DataStoreKeyValue> >::Add(pMessage, data.m_RequestHeaders);
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Size), sizeof(u32));
        _Type_qvector<_Type_byte>::Add(pMessage, data.m_RootCaCert);
        if (!isWithoutHeader) {
            u32 end = pMessage->m_pBuffer->m_ContentSize;
            pMessage->SetLength(start);
            _Type_uint32::Add(pMessage, end - start - sizeof(u32));
            pMessage->SetLength(end);
        }
    }
    // (inline)
    static inline void Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStoreReqGetInfoV1* pData)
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
        _Type_string::Extract(pMessage, &pData->m_Url);
        if (pMessage->m_IsError) {
            return;
        }
        _Type_qvector<DDLClassMetaType<DataStoreKeyValue> >::Extract(pMessage, &pData->m_RequestHeaders);
        if (pMessage->m_IsError) {
            return;
        }
        pMessage->ExtractPrimitive(&pData->m_Size);
        if (pMessage->m_IsError) {
            return;
        }
        _Type_qvector<_Type_byte>::Extract(pMessage, &pData->m_RootCaCert);
        if (pMessage->m_IsError) {
            return;
        }
        if (!isWithoutHeader) {
            DDLStructure::EndExtract(pMessage, start, size);
        }
    }

    u8 m_StructureVersion; // 0x04
    String m_Url; // 0x08
    qVector<DataStoreKeyValue> m_RequestHeaders; // 0x10
    u32 m_Size; // 0x1C
    qVector<u8> m_RootCaCert; // 0x20
};
ASSERT_OFFSET(_DDL_DataStoreReqGetInfoV1, m_RootCaCert, 0x20);
ASSERT_SIZE(_DDL_DataStoreReqGetInfoV1, 0x2C);
} // namespace nex
} // namespace nn
