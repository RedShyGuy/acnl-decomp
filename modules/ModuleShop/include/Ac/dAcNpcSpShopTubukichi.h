#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShopKodanuki.h"

// vtable +0x27BE8 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopTubukichi : public ::AcNpcSpShopKodanuki
{
public:
    AcNpcSpShopTubukichi(); // ModuleShop.cro +0x021B3C (import thunk 0x00150C78)
    virtual ~AcNpcSpShopTubukichi(); // ModuleShop.cro +0x021B64 slot 0x00
    u8 m_Unknown3280[0x7CC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopTubukichi, 0x3A4C);
