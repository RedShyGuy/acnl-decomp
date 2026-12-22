#include "nn/nex/nex__DDL_DynamicGathering.h"
#include "nn/nex/nex_DynamicGathering.h"

namespace nn {
namespace nex {
// 0x0072CECC slot 0x08 | fefates:bytes
nn::nex::Gathering* nn::nex::_DDL_DynamicGathering::Clone() const
{
    // (a new one, nothing is copied)
    return new DynamicGathering();
}

// 0x003846C8 slot 0x18
void nn::nex::_DDL_DynamicGathering::StreamIn(nn::nex::Message* pMessage) const
{
    Add(pMessage, *this);
}

// 0x0039B66C slot 0x1C | fefates:bytes
void nn::nex::_DDL_DynamicGathering::StreamOut(nn::nex::Message* pMessage)
{
    Extract(pMessage, this);
}

} // namespace nex
} // namespace nn
