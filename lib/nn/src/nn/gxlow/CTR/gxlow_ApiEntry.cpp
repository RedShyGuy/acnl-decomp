// gxlow_ApiEntry.cpp (file name is ours): what sead calls to switch the LCDs back on. It was a file of its own: sead
// calls this function and not StartLcdDisplay, and armlink put it right in front of StartLcdDisplay, so only a nop is
// left of it.
#include "nn/gxlow/CTR/CTR_Api.h"

namespace nn {
namespace gxlow {
namespace CTR {

// 0x001247D4 (name is ours)
void StartLcdDisplayEntry()
{
    StartLcdDisplay();
}

} // namespace CTR
} // namespace gxlow
} // namespace nn
