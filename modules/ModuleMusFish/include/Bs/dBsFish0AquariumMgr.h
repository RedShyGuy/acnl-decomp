#pragma once

#include "decomp.h"
#include "Bs/dBsAquariumMgr.h"

// vtable +0x2F9C8 in ModuleMusFish.cro, offset_to_top 0, 22 entries
class BsFish0AquariumMgr : public ::BsAquariumMgr
{
public:
    BsFish0AquariumMgr(); // ModuleMusFish.cro +0x0167C8 (import thunk 0x00150B90)
    virtual ~BsFish0AquariumMgr(); // ModuleMusFish.cro +0x00EBFC slot 0x00
};
ASSERT_SIZE(BsFish0AquariumMgr, 0x3C8);
