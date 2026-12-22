// ac_AcEntry.cpp (file name is ours): the functions other code calls to reach ac::Ac. They were a file of their own:
// the callers of ac (nex) call them and not the methods, and armlink put each one right in front of the method it
// calls, so only a nop is left of it.
#include "nn/ac/CTR/detail/ac_Ac.h"

namespace nn {
namespace ac {
namespace CTR {
namespace detail {

// 0x00345C80 (name is ours)
nn::Result nn::ac::CTR::detail::Ac::GetConnectingLocationEntry(unsigned char* pLocation)
{
    return GetConnectingLocation(pLocation);
}

} // namespace detail
} // namespace CTR
} // namespace ac
} // namespace nn
