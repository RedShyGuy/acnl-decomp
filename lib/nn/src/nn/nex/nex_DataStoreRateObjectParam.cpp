#include "nn/nex/nex_DataStoreRateObjectParam.h"

namespace nn {
namespace nex {
static inline void AddRateObjectParamDDL(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreRateObjectParam& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersion(pMessage, data.m_StructureVersion, 0);
        start = pMessage->m_pBuffer->m_ContentSize;
        _Type_uint32::Add(pMessage, 0);
    }
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_RatingValue), sizeof(s32));
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&data.m_AccessPassword), sizeof(u64));
    if (!isWithoutHeader) {
        u32 end = pMessage->m_pBuffer->m_ContentSize;
        pMessage->SetLength(start);
        _Type_uint32::Add(pMessage, end - start - sizeof(u32));
        pMessage->SetLength(end);
    }
}
static inline void AddInlineRateObjectParam(nn::nex::Message* pMessage, const qVector<DataStoreRateObjectParam>& vector)
{
    u32 count = vector.size();
    pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
    for (const DataStoreRateObjectParam *pEnd = vector.end(), *p = vector.begin(); p != pEnd; p++) {
        AddRateObjectParamDDL(pMessage, *p);
    }
}

// 0x003B24B4 slot 0x00
// 0x003B24B0 (deleting dtor)
nn::nex::DataStoreRateObjectParam::~DataStoreRateObjectParam()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

// 0x007D54C0 | fefates:bytes [tier B]
template <>
void _Type_qvector<DDLClassMetaType<DataStoreRateObjectParam> >::Add(Message* pMessage, const Type& vector)
{
    AddInlineRateObjectParam(pMessage, vector);
}

} // namespace nex
} // namespace nn
