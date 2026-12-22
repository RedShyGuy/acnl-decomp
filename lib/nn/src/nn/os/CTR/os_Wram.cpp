// The work RAM of the application (file name is ours)
#include "nn/os/CTR/CTR_Api.h"
#include "nn/applet/CTR/CTR_Api.h"
#include "nn/applet/CTR/detail/detail_Api.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/os/os_ThreadLocalRegion.h"
#include <stdlib.h>

namespace nn {
namespace os {
namespace CTR {
// 0x0097F00C (names are ours)
uptr s_WramAddress;
// 0x0097F010
size_t s_WramSize;

// 0x0014316C
bool IsWramEnabled()
{
    return s_WramSize != 0;
}

// 0x00144B60 | tier C
size_t GetWramSize()
{
    return s_WramSize;
}

// 0x00144B70 | tier C
uptr GetWramAddress()
{
    return s_WramAddress;
}
} // namespace CTR
} // namespace os
} // namespace nn
