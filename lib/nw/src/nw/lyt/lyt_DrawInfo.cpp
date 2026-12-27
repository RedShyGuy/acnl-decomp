#include "nw/lyt/lyt_DrawInfo.h"

#include "nn/math/math_ARMv6.h"

namespace nw {
namespace lyt {
// 0x00132304
nw::lyt::DrawInfo::DrawInfo()
    : m_ViewMtx(nn::math::MTX34::Identity()), m_LocationAdjustScale(1.0f, 1.0f), m_GlobalAlpha(1.0f), m_pGraphicsResource(NULL),
      m_pLayout(NULL), m_Flag()
{
}

// 0x004BC8FC slot 0x00 (name is ours)
// 0x004BC8F8 (deleting dtor)
nw::lyt::DrawInfo::~DrawInfo()
{
    // empty (in the original too)
}

// 0x00148D3C
void nw::lyt::DrawInfo::SetProjectionMtx(const nn::math::MTX44& mtx)
{
    nn::math::ARMv6::MTX44CopyAsm(&m_ProjMtx, &mtx);
}

} // namespace lyt
} // namespace nw
