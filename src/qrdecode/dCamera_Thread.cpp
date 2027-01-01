#include "sead/seadThread.h"
#include "qrdecode/dCamera_Thread.h"
#include "nn/camera/CTR/detail/detail_Api.h"
#include "nn/os/os_WaitObject.h"
#include "nn/os/CTR/detail/detail_Api.h"
#include <string.h>

// 0x006CA3E8
bool Func6CA3E8();
// 0x006CB088
void Func6CB088(void* buffer, u32 size);
// 0x006CA1CC
bool Func6CA1CC();
// 0x006CA404
void Func6CA404();

namespace qrdecode {
namespace {
struct CameraThreadState {
    bool m_IsInitialized;           // 0x00
    bool m_IsCapturing;             // 0x01
    u8 m_Unknown02[2];              // 0x02
    void* m_Buffer0;                // 0x04
    void* m_Buffer1;                // 0x08
    Camera::Thread* m_Thread;       // 0x0C
    u32 m_ImageSize;                // 0x10
    u32 m_TransferBytes;            // 0x14
    u32 m_OutputBytes;              // 0x18
    nn::Handle m_BufferErrorEvent;  // 0x1C
    nn::Handle m_VsyncEvent;        // 0x20
    nn::Handle m_Event;             // 0x24
};

} // namespace

// 0x009581EC
extern CameraThreadState s_CameraThreadState;
// 0x00958210
extern nn::Handle s_CameraEvent;
struct CameraWaitData { char name[8]; nn::os::WaitObject* objects[2]; };
// 0x0088840C
extern const CameraWaitData s_CameraWaitData;

// 0x006CA7C0 slot 0x00 | slot vf_0x00 of sead::IDisposer
qrdecode::Camera::Thread::~Thread()
{
}

// 0x006CA694 slot 0x40 | virtual slot, introduced by sead::Thread
void qrdecode::Camera::Thread::vf_0x40()
{
    struct Locals {
        nn::os::WaitObject* objects[2];
        s32 index;
    };
    const CameraWaitData* pWaitData = &s_CameraWaitData;
    Locals locals;
    memcpy(locals.objects, pWaitData->objects, sizeof(locals.objects));
    void* buffer = s_CameraThreadState.m_Buffer0;
    u32 imageSize = s_CameraThreadState.m_ImageSize;
    s16 transferUnit = static_cast<s16>(s_CameraThreadState.m_TransferBytes);
    nn::camera::CTR::detail::SetReceiving(&s_CameraThreadState.m_Event, buffer, nn::camera::CTR::PORT_CAM1, imageSize,
                                          transferUnit);
    nn::os::WaitObject** pObjects = locals.objects;
    s32 count = 1;
    ++count;
    nn::Result result = nn::os::WaitObject::WaitMultiple(&locals.index, pObjects, count, false, -1);
    if (IsFailure(result)) {
        nn::os::CTR::detail::HandleInternalError(result);
    }
    if (locals.index == 0) {
        if (Func6CA3E8()) {
            return;
        }
        Func6CB088(s_CameraThreadState.m_Buffer0, s_CameraThreadState.m_ImageSize);
        if (!Func6CA1CC()) {
            return;
        }
        memcpy(s_CameraThreadState.m_Buffer1, s_CameraThreadState.m_Buffer0, s_CameraThreadState.m_ImageSize);
        Func6CA404();
    } else if (locals.index == 1) {
        nn::camera::CTR::detail::StopCapture(nn::camera::CTR::PORT_CAM1);
        nn::camera::CTR::detail::ClearBuffer(nn::camera::CTR::PORT_CAM1);
        void* buffer = s_CameraThreadState.m_Buffer0;
        u32 imageSize = s_CameraThreadState.m_ImageSize;
        s16 transferUnit = static_cast<s16>(s_CameraThreadState.m_TransferBytes);
        nn::camera::CTR::detail::SetReceiving(&s_CameraEvent, buffer, nn::camera::CTR::PORT_CAM1, imageSize, transferUnit);
        nn::camera::CTR::detail::StartCapture(nn::camera::CTR::PORT_CAM1);
    }
}

} // namespace qrdecode
