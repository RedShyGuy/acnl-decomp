#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"

namespace ftr {
// vtable +0x2BA10 in ModuleFtr.cro, offset_to_top 0, 2 entries
class HousePartsTexLoader : public ::g3d::ResourceLoader
{
public:
    HousePartsTexLoader(); // ModuleFtr.cro +0x01AC30 (import thunk 0x00150858)
};
} // namespace ftr
