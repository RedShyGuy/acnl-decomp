#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShopPolice.h"

// vtable +0x2364 in ModulePoliceBox.cro, offset_to_top 0, 100 entries
class AcNpcSpShopPoliceA : public ::AcNpcSpShopPolice
{
public:
    AcNpcSpShopPoliceA(); // ModulePoliceBox.cro +0x001640 (import thunk 0x00150B38)
    virtual ~AcNpcSpShopPoliceA(); // ModulePoliceBox.cro +0x00166C slot 0x00
    u8 m_Unknown3280[0x7CC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopPoliceA, 0x3A4C);
