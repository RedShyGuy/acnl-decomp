#include "nn/nex/nex__DDL_DataStoreChangeMetaParam.h"
#include "nn/nex/nex_DataStoreChangeMetaParam.h"

namespace nn {
namespace nex {
// 0x003C15BC
nn::nex::_DDL_DataStoreChangeMetaParam& nn::nex::_DDL_DataStoreChangeMetaParam::operator=(const nn::nex::_DDL_DataStoreChangeMetaParam& other)
{
    m_StructureVersion = other.m_StructureVersion;
    m_DataId = other.m_DataId;
    m_ModifiesFlag = other.m_ModifiesFlag;
    m_Name = other.m_Name;
    m_Permission = other.m_Permission;
    m_DelPermission = other.m_DelPermission;
    m_Period = other.m_Period;
    m_MetaBinary = other.m_MetaBinary;
    m_Tags = other.m_Tags;
    m_UpdatePassword = other.m_UpdatePassword;
    m_ReferredCnt = other.m_ReferredCnt;
    m_DataType = other.m_DataType;
    m_Status = other.m_Status;
    m_CompareParam = other.m_CompareParam;
    m_PersistenceTarget = other.m_PersistenceTarget;
    return *this;
}

static inline void WriteVersionFromHighest(nn::nex::Message* pMessage, const u8& version, u8 maxVersion)
{
    u8 current;
    u8 highest = maxVersion;
    current = version;
    const u8& h = highest;
    pMessage->AppendRaw(&DDLStructure::LowerVersionFromHighest(h, current), sizeof(u8));
}

// 0x003C12A0
void nn::nex::_DDL_DataStoreChangeMetaParam::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreChangeMetaParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        const u8& version = data.m_StructureVersion;
        WriteVersionFromHighest(pMessage, version, 1);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ModifiesFlag), sizeof(u32));
    _Type_string::Add(pMessage, data.m_Name);
    DDLClassMetaType<DataStorePermission>::Add(pMessage, data.m_Permission);
    DDLClassMetaType<DataStorePermission>::Add(pMessage, data.m_DelPermission);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Period), sizeof(u16));
    _Type_qBuffer::Add(pMessage, data.m_MetaBinary);
    _Type_qvector<_Type_string>::AddThroughReference(pMessage, data.m_Tags);
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_UpdatePassword), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_ReferredCnt), sizeof(u32));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataType), sizeof(u16));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Status), sizeof(u8));
    DDLClassMetaType<DataStoreChangeMetaCompareParam>::Add(pMessage, data.m_CompareParam);
    // (a condition of its own: with it the inlined Add reuses the stack slots as in the original)
    if (!isWithoutHeader && data.m_StructureVersion >= 1) {
        DDLClassMetaType<DataStorePersistenceTarget>::Add(pMessage, data.m_PersistenceTarget);
    }
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}
} // namespace nex
} // namespace nn
