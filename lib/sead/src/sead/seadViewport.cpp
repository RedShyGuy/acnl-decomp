#include "sead/seadViewport.h"
#include "sead/seadFrameBuffer.h"

namespace sead {
// 0x00561D4C (name is ours)
void sead::Viewport::setByFrameBuffer(const LogicalFrameBuffer& frameBuffer)
{
    switch (mDevicePosture) {
    case Graphics::DEVICE_POSTURE_SAME:
    case Graphics::DEVICE_POSTURE_ROTATE_180:
    case Graphics::DEVICE_POSTURE_FLIP_X:
    case Graphics::DEVICE_POSTURE_FLIP_Y:
        set(0.0f, 0.0f, frameBuffer.mVirtualSize.x, frameBuffer.mVirtualSize.y);
        break;
    case Graphics::DEVICE_POSTURE_ROTATE_90:
    case Graphics::DEVICE_POSTURE_ROTATE_270:
        set(0.0f, 0.0f, frameBuffer.mVirtualSize.y, frameBuffer.mVirtualSize.x);
        break;
    default:
        break;
    }
}

// 0x00561DF8 (name is ours)
sead::Viewport::Viewport(const LogicalFrameBuffer& frameBuffer)
    : BoundBox2<f32>(), mDevicePosture(Graphics::s_DefaultDevicePosture)
{
    setByFrameBuffer(frameBuffer);
}

// 0x00561E4C (name is ours)
sead::Viewport::Viewport() : BoundBox2<f32>(), mDevicePosture(Graphics::s_DefaultDevicePosture)
{
    const LogicalFrameBuffer* frameBuffer = FrameBuffer::s_pBoundFrameBuffer;
    if (frameBuffer != nullptr) {
        setByFrameBuffer(*frameBuffer);
    } else {
        set(0.0f, 0.0f, 32.0f, 32.0f);
    }
}

// 0x00561F6C slot 0x00
// 0x00561F68 (deleting dtor)
sead::Viewport::~Viewport()
{
    // empty (in the original too)
}
} // namespace sead

// 0x0074FFEC (name is ours)
void sead::Viewport::getOnFrameBufferPos(Vector2<f32>* pos, const LogicalFrameBuffer& frameBuffer) const
{
    const f32 x = mMin.x;
    const f32 y = mMin.y;
    pos->x = x;
    pos->y = y;
    switch (mDevicePosture) {
    case Graphics::DEVICE_POSTURE_ROTATE_90:
        pos->x = y;
        pos->y = frameBuffer.mVirtualSize.y - (mMax.x - mMin.x) - x;
        break;
    case Graphics::DEVICE_POSTURE_ROTATE_270:
        pos->x = frameBuffer.mVirtualSize.x - (mMax.y - mMin.y) - y;
        pos->y = x;
        break;
    case Graphics::DEVICE_POSTURE_ROTATE_180:
        pos->x = frameBuffer.mVirtualSize.x - (mMax.x - mMin.x) - x;
        pos->y = frameBuffer.mVirtualSize.y - (mMax.y - mMin.y) - y;
        break;
    case Graphics::DEVICE_POSTURE_FLIP_X:
        pos->x = frameBuffer.mVirtualSize.x - (mMax.x - mMin.x) - x;
        break;
    case Graphics::DEVICE_POSTURE_FLIP_Y:
        pos->y = frameBuffer.mVirtualSize.y - (mMax.y - mMin.y) - y;
        break;
    default:
        break;
    }
    pos->x = pos->x / frameBuffer.mVirtualSize.x;
    pos->y = pos->y / frameBuffer.mVirtualSize.y;
    pos->x = (frameBuffer.mPhysicalArea.mMax.x - frameBuffer.mPhysicalArea.mMin.x) * pos->x;
    pos->y = (frameBuffer.mPhysicalArea.mMax.y - frameBuffer.mPhysicalArea.mMin.y) * pos->y;
    pos->x = pos->x + frameBuffer.mPhysicalArea.mMin.x;
    pos->y = pos->y + frameBuffer.mPhysicalArea.mMin.y;
}

// 0x00750154 (name is ours)
void sead::Viewport::getOnFrameBufferSize(Vector2<f32>* size, const LogicalFrameBuffer& frameBuffer) const
{
    const f32 width = mMax.x - mMin.x;
    const f32 height = mMax.y - mMin.y;
    size->x = width;
    size->y = height;
    switch (mDevicePosture) {
    case Graphics::DEVICE_POSTURE_ROTATE_90:
    case Graphics::DEVICE_POSTURE_ROTATE_270:
        size->x = height;
        size->y = width;
        break;
    default:
        break;
    }
    size->x = size->x / frameBuffer.mVirtualSize.x;
    size->y = size->y / frameBuffer.mVirtualSize.y;
    size->x = (frameBuffer.mPhysicalArea.mMax.x - frameBuffer.mPhysicalArea.mMin.x) * size->x;
    size->y = (frameBuffer.mPhysicalArea.mMax.y - frameBuffer.mPhysicalArea.mMin.y) * size->y;
}

// 0x007501E0 (name is ours)
void sead::Viewport::apply() const
{
    const LogicalFrameBuffer* frameBuffer = FrameBuffer::s_pBoundFrameBuffer;
    if (frameBuffer == NULL) {
        return;
    }
    Vector2<f32> pos;
    getOnFrameBufferPos(&pos, *frameBuffer);
    Vector2<f32> size;
    getOnFrameBufferSize(&size, *frameBuffer);
    Graphics::s_pInstance->setViewportImpl(pos.x, pos.y, size.x, size.y);
    Graphics::s_pInstance->setScissorImpl(pos.x, pos.y, size.x, size.y);
}
