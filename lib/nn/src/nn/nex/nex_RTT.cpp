#include "nn/nex/nex_RTT.h"

namespace nn {
namespace nex {
// 0x0089986C
const unsigned long RTT::MIN_DEVIATION = 33;
// 0x00899870
const u32 RTT::INITIAL_DEVIATION;

// 0x003CD050 slot 0x00
// 0x003CD038 (deleting dtor)
nn::nex::RTT::~RTT()
{
    // nothing to do
}

const u32& nn::nex::RTT::GetInitialDeviation()
{
    return INITIAL_DEVIATION;
}

} // namespace nex
} // namespace nn
