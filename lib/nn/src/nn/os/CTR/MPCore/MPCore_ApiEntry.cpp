// MPCore_ApiEntry.cpp (file name is ours): what nn::os::Initialize calls to set up the device
// addresses. It was a file of its own: Initialize calls this function and not
// InitializeDeviceAddress, and armlink put it right behind Initialize, so the tail call of
// Initialize became a nop.
#include "nn/os/CTR/MPCore/MPCore_Api.h"

namespace nn {
namespace os {
namespace CTR {
namespace MPCore {

// 0x0011DF24 (name is ours)
void InitializeDeviceAddressEntry()
{
    InitializeDeviceAddress();
}

} // namespace MPCore
} // namespace CTR
} // namespace os
} // namespace nn
