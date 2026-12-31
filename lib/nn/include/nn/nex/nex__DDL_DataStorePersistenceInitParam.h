#pragma once

#include "decomp.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_RootObject.h"

namespace nn {
namespace nex {
// The DDL part of DataStorePersistenceInitParam (DataStore). The member names are from the DDL declarations in the binary.
// RTTI N2nn3nex34_DDL_DataStorePersistenceInitParamE @ 0x008CF364
// vtable 0x008FF704 (vptr 0x008FF70C), offset_to_top 0, 2 entries
class _DDL_DataStorePersistenceInitParam : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_DataStorePersistenceInitParam() : m_StructureVersion(0) {}
    // 0x003CB924 (deleting dtor)
    virtual ~_DDL_DataStorePersistenceInitParam() {} // 0x003CB928 slot 0x00
    _DDL_DataStorePersistenceInitParam& operator=(const _DDL_DataStorePersistenceInitParam& other); // 0x003CB92C

    // (inline)
    static inline void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePersistenceInitParam& data)
    {
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 start = 0;
        if (!isWithoutHeader) {
            DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
            start = pMessage->m_pBuffer->m_ContentSize;
            _Type_uint32::Add(pMessage, 0);
        }
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_PersistenceSlotId), sizeof(u16));
        *pMessage << data.m_DeleteLastObject;
        if (!isWithoutHeader) {
            u32 end = pMessage->m_pBuffer->m_ContentSize;
            pMessage->SetLength(start);
            _Type_uint32::Add(pMessage, end - start - sizeof(u32));
            pMessage->SetLength(end);
        }
    }
    // (inline)
    static inline void Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStorePersistenceInitParam* pData)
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
        pMessage->ExtractPrimitive(&pData->m_PersistenceSlotId);
        if (pMessage->m_IsError) {
            return;
        }
        pMessage->ExtractPrimitive(reinterpret_cast<u8*>(&pData->m_DeleteLastObject));
        if (pMessage->m_IsError) {
            return;
        }
        if (!isWithoutHeader) {
            DDLStructure::EndExtract(pMessage, start, size);
        }
    }

    u8 m_StructureVersion; // 0x04
    u16 m_PersistenceSlotId; // 0x06
    bool m_DeleteLastObject; // 0x08
};
ASSERT_OFFSET(_DDL_DataStorePersistenceInitParam, m_DeleteLastObject, 0x8);
ASSERT_SIZE(_DDL_DataStorePersistenceInitParam, 0xC);
} // namespace nex
} // namespace nn
