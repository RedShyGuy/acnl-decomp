#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x2E2E4 in ModuleMusFish.cro, offset_to_top 0, 20 entries
// vtable +0x2E340 in ModuleMusFish.cro, offset_to_top -72, 11 entries
// vtable +0x2E39C in ModuleMusFish.cro, offset_to_top -456, 11 entries
class AcFsMuObjSimple : public ::Actor, public ::ResourceLoadAsyncSkeletal
{
public:
    AcFsMuObjSimple(); // ModuleMusFish.cro +0x00A8CC (import thunk 0x00150830)
    virtual ~AcFsMuObjSimple(); // ModuleMusFish.cro +0x00A958 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMusFish.cro +0x00A618 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMusFish.cro +0x00A89C slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMusFish.cro +0x00A798 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMusFish.cro +0x00A5F4 slot 0x30
    u8 m_Unknown194[0x48]; // 0x194 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuObjSimple, 0x1DC);
