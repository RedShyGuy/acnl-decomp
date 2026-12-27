#include "mutil/dLoaderWrapper.h"

namespace mutil {

// 0x005B2470
// 0x005B2460 (deleting dtor)
mutil::LoaderWrapper::~LoaderWrapper()
{
    // (only the bases are destroyed)
}

} // namespace mutil
