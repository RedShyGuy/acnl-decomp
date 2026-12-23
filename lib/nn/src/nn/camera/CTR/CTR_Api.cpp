// The camera library as a whole (file name is ours)
#include "nn/camera/CTR/detail/detail_Api.h"
#include <string.h>
#include "nn/camera/CTR/detail/camera_Camera.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/os/CTR/CTR_Api.h"
#include "nn/os/os_Api.h"
#include "nn/srv/srv_Api.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace camera {
namespace CTR {
// the library was initialized (the inline Initialize sets it; name is ours)
// 0x009581EC
bool s_IsInitialized;

// 0x0012DE08
void Finalize()
{
    if (s_IsInitialized) {
        detail::FinalizeBase(&detail::s_Session);
    }
    s_IsInitialized = false;
}
} // namespace CTR
} // namespace camera
} // namespace nn
