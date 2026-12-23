// The session of frd:a (file name is ours)
#include "nn/friends/CTR/detail/friends_Friends.h"
#include "nn/friends/CTR/detail/detail_Api.h"
#include "nn/os/os_CriticalSection.h"
#include <string.h>
#include "nn/os/os_ThreadLocalRegion.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace friends {
namespace CTR {
namespace detail {
// 0x0097E8B8
nn::Handle s_SessionAdmin;

// 0x0012BDAC | fefates:callgraph [tier C]
bool IsInitializedAdmin()
{
    nn::os::CriticalSection::ScopedLock lock(s_Lock);
    bool isInitialized = s_SessionAdmin.IsValid();
    return isInitialized;
}
} // namespace detail
} // namespace CTR
} // namespace friends
} // namespace nn
