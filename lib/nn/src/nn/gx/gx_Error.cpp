// The error of the GL functions (file name is ours)
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/detail/detail_Api.h"

namespace nn {
namespace gx {
namespace detail {
// 0x00975AA4 (name is ours)
GLenum s_Error;
} // namespace detail
} // namespace gx
} // namespace nn

// 0x00127D94 | libgarden [tier A]
extern "C" GLenum glGetError()
{
    GLenum error = nn::gx::detail::s_Error;
    nn::gx::detail::s_Error = 0;
    return error;
}
