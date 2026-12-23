// mic_MicEntry.cpp (file name is ours): the functions other code calls to reach mic::Mic. They were a file of their
// own: the callers of mic (the game) call them and not the methods, and armlink put each one right in front of the
// method it calls, so only a nop is left of it.
#include "nn/mic/CTR/detail/mic_Mic.h"

namespace nn {
namespace mic {
namespace CTR {
namespace detail {

// 0x00140B5C | tier B
nn::Result nn::mic::CTR::detail::Mic::SetMicBiasEntry(bool enable)
{
    return SetMicBias(enable);
}

// 0x00354A8C | tier B
nn::Result nn::mic::CTR::detail::Mic::SetPGABEntry(u8 gain)
{
    return SetPGAB(gain);
}

} // namespace detail
} // namespace CTR
} // namespace mic
} // namespace nn
