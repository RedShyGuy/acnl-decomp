#include "nn/camera/CTR/detail/camera_Camera.h"
#include "nn/camera/CTR/detail/detail_Api.h"

// (file name ours) InitializeBase and FinalizeBase address s_IsInitialized on its own (an external
// object), ArriveApplication and LeaveApplication address both objects through one base: the
// objects and these two functions are in a file of their own.

namespace nn {
namespace camera {
namespace CTR {
namespace detail {
namespace {
// status, status changed, 1: the camera is asleep (module cam; the name is ours)
const bit32 RESULT_STATUS_CHANGED = 0xC9405001;
} // namespace

// the cameras that were active when the application left
// 0x0097E820
CameraSelect s_SleepCamera;
// 0x0097E821
bool s_IsInitialized;

// 0x0012BD6C | fefates:bytes [tier B]
void ArriveApplication()
{
    if (s_IsInitialized) {
        if (Camera::Activate(s_SleepCamera) == RESULT_STATUS_CHANGED) {
            Camera::SetSleepCamera(s_SleepCamera);
        }
    }
}

// 0x00131D38 | fefates:bytes [tier B]
nn::Result LeaveApplication()
{
    if (!s_IsInitialized) {
        return nn::Result();
    }
    CameraSelect activated;
    nn::Result result = Camera::GetActivatedCamera(&activated);
    if (result.IsFailure()) {
        return result;
    }
    CameraSelect sleeping;
    result = Camera::GetSleepCamera(&sleeping);
    if (result.IsFailure()) {
        return result;
    }
    s_SleepCamera = static_cast<CameraSelect>(activated | sleeping);
    result = Camera::Activate(SELECT_NONE);
    if (result == RESULT_STATUS_CHANGED) {
        result = Camera::SetSleepCamera(SELECT_NONE);
    }
    return result;
}

} // namespace detail
} // namespace CTR
} // namespace camera
} // namespace nn
