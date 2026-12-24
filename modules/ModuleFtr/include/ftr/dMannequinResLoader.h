#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"

namespace ftr {
// vtable +0x2BA00 in ModuleFtr.cro, offset_to_top 0, 2 entries
class MannequinResLoader : public ::g3d::ResourceLoader
{
public:
    MannequinResLoader(); // ModuleFtr.cro +0x01A81C (import thunk 0x001504A0)
};
} // namespace ftr
