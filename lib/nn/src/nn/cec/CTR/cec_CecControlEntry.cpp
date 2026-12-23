// cec_CecControlEntry.cpp (file name is ours): Initialize with an allocator was a file of its own

#include "nn/cec/CTR/cec_CecControl.h"
#include "nn/cec/CTR/CTR_Api.h"

namespace nn {
namespace cec {
namespace CTR {
// 0x0034D348 | nintendogs:callseq [tier C]
nn::Result nn::cec::CTR::CecControl::Initialize(nn::fnd::IAllocator& allocator)
{
    SetAllocFunc(allocator);
    return Initialize();
}
} // namespace CTR
} // namespace cec
} // namespace nn
