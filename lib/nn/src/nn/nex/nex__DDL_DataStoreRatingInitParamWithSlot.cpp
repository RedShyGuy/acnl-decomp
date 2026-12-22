#include "nn/nex/nex__DDL_DataStoreRatingInitParamWithSlot.h"
#include "nn/nex/nex_DataStoreRatingInitParamWithSlot.h"

namespace nn {
namespace nex {
// 0x003CC3F8
nn::nex::_DDL_DataStoreRatingInitParamWithSlot& nn::nex::_DDL_DataStoreRatingInitParamWithSlot::operator=(const nn::nex::_DDL_DataStoreRatingInitParamWithSlot& other)
{
    m_StructureVersion = other.m_StructureVersion;
    m_Slot = other.m_Slot;
    m_Param = other.m_Param;
    return *this;
}

} // namespace nex
} // namespace nn
