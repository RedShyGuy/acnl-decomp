#include "nn/nex/nex__DDL_DataStoreGetMetaParam.h"
#include "nn/nex/nex_DataStoreGetMetaParam.h"

namespace nn {
namespace nex {
// (inline) _DDL_DataStorePersistenceTarget::Add as this Add has it inlined: the version in two steps from the highest
// revision, and the offset declared before the flag
static inline void AddGetMetaPersistenceTarget(Message* pMessage, const DataStorePersistenceTarget& data)
{
    u32 start = 0;
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    if (!isWithoutHeader) {
        DDLStructure::AddVersionFromHighestInTwoSteps(pMessage, data.m_StructureVersion, 0);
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

// 0x003BBA30
void nn::nex::_DDL_DataStoreGetMetaParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreGetMetaParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
    AddGetMetaPersistenceTarget(pMessage, data.m_PersistenceTarget);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ResultOption), sizeof(u8));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_AccessPassword), sizeof(u64));
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}
} // namespace nex
} // namespace nn
