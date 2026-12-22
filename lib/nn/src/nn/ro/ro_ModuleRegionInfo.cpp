// ro_ModuleRegionInfo.cpp (file name is ours): GetRegionInfo was a file of its own (in the file of
// MakeRegionInfo ARMCC would inline it)

#include "nn/ro/detail/detail_Api.h"
#include "nn/ro/ro_Module.h"

namespace nn {
namespace ro {
// 0x0034CF54 (name is ours)
void Module::GetRegionInfo(RegionInfo* info) const
{
    detail::MakeRegionInfo(info, this);
}
} // namespace ro
} // namespace nn
