#include "nn/nex/nex_DataStoreRatingTarget.h"

namespace nn {
namespace nex {
static inline void AddRatingTargetDDL(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreRatingTarget& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_DataId), sizeof(u64));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_Slot), sizeof(s8));
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}
static inline void AddInlineRatingTarget(nn::nex::Message* pMessage, const qVector<DataStoreRatingTarget>& vector)
{
    u32 count = vector.size();
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
    for (const DataStoreRatingTarget *pEnd = vector.end(), *p = vector.begin(); p != pEnd; p++) {
        AddRatingTargetDDL(pMessage, *p);
    }
}

// 0x0039842C slot 0x00
// 0x00398428 (deleting dtor)
nn::nex::DataStoreRatingTarget::~DataStoreRatingTarget()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

// 0x007D539C | fefates:bytes [tier B]
template <>
void _Type_qvector<DDLClassMetaType<DataStoreRatingTarget> >::Add(Message* pMessage, const Type& vector)
{
    AddInlineRatingTarget(pMessage, vector);
}

} // namespace nex
} // namespace nn
