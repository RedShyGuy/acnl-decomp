#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"

namespace ftr {
// vtable +0x2B9F0 in ModuleFtr.cro, offset_to_top 0, 2 entries
class BaseModelResLoader : public ::g3d::ResourceLoader
{
public:
    BaseModelResLoader(); // ModuleFtr.cro +0x01A1EC (import thunk 0x00150580)
};
} // namespace ftr
