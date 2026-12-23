// The names of the ports of APT (file name is ours)
#include "nn/applet/CTR/detail/detail_Api.h"

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
// 0x0097E7E4
const char* s_PortNames[2] = {"APT:S", "APT:U"};
} // namespace detail

// 0x0012ACD0 | tier C
void SetUserPortName()
{
    detail::SetPortName(detail::s_PortNames[1]);
}
} // namespace CTR
} // namespace applet
} // namespace nn
