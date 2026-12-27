#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShopPolice.h"

// vtable +0x24FC in ModulePoliceBox.cro, offset_to_top 0, 100 entries
class AcNpcSpShopPoliceB : public ::AcNpcSpShopPolice
{
public:
    AcNpcSpShopPoliceB(); // ModulePoliceBox.cro +0x00188C (import thunk 0x00150B40)
    virtual ~AcNpcSpShopPoliceB(); // ModulePoliceBox.cro +0x0018B8 slot 0x00
    u8 m_Unknown3280[0x7CC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopPoliceB, 0x3A4C);
