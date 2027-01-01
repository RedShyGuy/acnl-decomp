#include "nn/nex/nex__DDL_DataStoreRatingTarget.h"
#include "nn/nex/nex_DataStoreRatingTarget.h"

namespace nn {
namespace nex {
// 0x003BBCEC
__attribute__((noinline)) void nn::nex::_DDL_DataStoreRatingTarget::Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStoreRatingTarget& data)
{
    bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
    u32 start = 0;
    if (!isWithoutHeader) {
        DDLStructure::AddVersionInTwoSteps(pMessage, data.m_StructureVersion, 0);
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

} // namespace nex
} // namespace nn
