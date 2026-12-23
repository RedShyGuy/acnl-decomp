// The state of the GL functions (file name is ours)
#include "nn/gx/gx_Api.h"
#include "nn/gx/detail/gx_Inline.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include <string.h>
#include "nn/gxlow/CTR/detail/detail_Api.h"
using nn::gx::detail::GlState;
using namespace nn::gx::detail;

namespace nn {
namespace gx {
namespace detail {
// 0x0097E7A4 (name is ours)
GlState* s_pGlState;
} // namespace detail
} // namespace gx
} // namespace nn
