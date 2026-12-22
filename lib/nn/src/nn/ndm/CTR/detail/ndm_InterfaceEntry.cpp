// ndm_InterfaceEntry.cpp (file name is ours): the functions other code calls to reach ndm::Interface. They were a file
// of their own: the callers of ndm (uds, ac and nn::ndm::SetupDaemonsDefault) call them and not the methods, and
// armlink put each one right in front of the method it calls, so only a nop is left of it.
#include "nn/ndm/CTR/detail/ndm_Interface.h"

namespace nn {
namespace ndm {
namespace CTR {
namespace detail {

// 0x0012475C (name is ours)
nn::Result nn::ndm::CTR::detail::Interface::OverrideDefaultDaemonsEntry(bit32 mask)
{
    return OverrideDefaultDaemons(mask);
}

// 0x00354B30 (name is ours)
nn::Result nn::ndm::CTR::detail::Interface::EnterExclusiveStateEntry(s32 mode)
{
    return EnterExclusiveState(mode);
}

// 0x00354B74 (name is ours)
nn::Result nn::ndm::CTR::detail::Interface::LeaveExclusiveStateEntry()
{
    return LeaveExclusiveState();
}

} // namespace detail
} // namespace CTR
} // namespace ndm
} // namespace nn
