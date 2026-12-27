#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0x2EA9C in ModuleMusFish.cro, offset_to_top 0, 16 entries
class BsFishMuseumMgr : public ::Base
{
public:
    BsFishMuseumMgr(); // ModuleMusFish.cro +0x00DAE0 (import thunk 0x00150938)
    virtual ~BsFishMuseumMgr(); // ModuleMusFish.cro +0x00DBDC slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMusFish.cro +0x00D540 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMusFish.cro +0x00D9B4 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMusFish.cro +0x00D820 slot 0x24
    u8 m_Unknown14[0x348]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsFishMuseumMgr, 0x35C);
