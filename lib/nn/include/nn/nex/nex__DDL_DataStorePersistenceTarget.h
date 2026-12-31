#pragma once

#include "decomp.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_RootObject.h"

namespace nn {
namespace nex {
// The DDL part of DataStorePersistenceTarget (DataStore). The member names are from the DDL declarations in the binary.
// RTTI N2nn3nex31_DDL_DataStorePersistenceTargetE @ 0x008CF260
// vtable 0x008FF54C (vptr 0x008FF554), offset_to_top 0, 2 entries
class _DDL_DataStorePersistenceTarget : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_DataStorePersistenceTarget() : m_StructureVersion(0) {}
    // 0x003C6DE0 (deleting dtor)
    virtual ~_DDL_DataStorePersistenceTarget() {} // 0x003C6DE4 slot 0x00
    _DDL_DataStorePersistenceTarget& operator=(const _DDL_DataStorePersistenceTarget& other); // 0x003C6DE8

    // (inline)
    static inline void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePersistenceTarget& data)
    {
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        u32 start = 0;
        if (!isWithoutHeader) {
            DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
            start = pMessage->m_pBuffer->m_ContentSize;
            _Type_uint32::Add(pMessage, 0);
        }
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_OwnerId), sizeof(u32));
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_PersistenceSlotId), sizeof(u16));
        if (!isWithoutHeader) {
            u32 end = pMessage->m_pBuffer->m_ContentSize;
            pMessage->SetLength(start);
            _Type_uint32::Add(pMessage, end - start - sizeof(u32));
            pMessage->SetLength(end);
        }
    }
    // (inline)
    static inline void Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStorePersistenceTarget* pData)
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
        pMessage->ExtractPrimitive(&pData->m_PersistenceSlotId);
        if (pMessage->m_IsError) {
            return;
        }
        if (!isWithoutHeader) {
            DDLStructure::EndExtract(pMessage, start, size);
        }
    }

    u8 m_StructureVersion; // 0x04
    u32 m_OwnerId; // 0x08
    u16 m_PersistenceSlotId; // 0x0C
};
ASSERT_OFFSET(_DDL_DataStorePersistenceTarget, m_PersistenceSlotId, 0xC);
ASSERT_SIZE(_DDL_DataStorePersistenceTarget, 0x10);
} // namespace nex
} // namespace nn
