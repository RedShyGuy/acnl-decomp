#include "graphic/dScreenCamera.h"

#include "ssys/ma/lyt/dLayout.h"
#include <math.h>

namespace graphic {
// 0x007132D8 (name is ours)
const nn::math::MTX34& graphic::ScreenCamera::GetViewMatrix(u32 drawMode) const
{
    return drawMode == ssys::ma::lyt::Layout::DRAW_MODE_TOP_LEFT ? m_LeftMatrices.view : m_RightMatrices.view;
}

// 0x007132E8 (name is ours)
s32 graphic::ScreenCamera::GetParallaxPixels(f32 distance) const
{
    // the width of the top screen
    const f32 SCREEN_WIDTH = 400.0f;
    return static_cast<s32>(std::floor(GetParallax(distance) * SCREEN_WIDTH + 0.5f));
}

// 0x00713318 (name is ours)
const nn::math::MTX44& graphic::ScreenCamera::GetProjectionMatrix(u32 drawMode) const
{
    return drawMode == ssys::ma::lyt::Layout::DRAW_MODE_TOP_LEFT ? m_LeftMatrices.projection
                                                                  : m_RightMatrices.projection;
}

// 0x00713328 (name is ours)
const nn::math::MTX34& graphic::ScreenCamera::GetInverseViewMatrix(u32 drawMode) const
{
    return drawMode == ssys::ma::lyt::Layout::DRAW_MODE_TOP_LEFT ? m_LeftMatrices.inverseView
                                                                  : m_RightMatrices.inverseView;
}

} // namespace graphic
