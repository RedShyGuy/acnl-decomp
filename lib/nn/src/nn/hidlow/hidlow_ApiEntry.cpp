// hidlow_ApiEntry.cpp (file name is ours): GatherStartAndSelect for a PadStatus was a file of its own

#include "nn/hidlow/hidlow_Api.h"

namespace nn {
namespace hidlow {
// 0x00484340 | nintendogs:callgraph [tier A]
void GatherStartAndSelect(nn::hid::CTR::PadStatus* pStatus)
{
    GatherStartAndSelect(pStatus->hold, pStatus->trigger, pStatus->release);
}
} // namespace hidlow
} // namespace nn
