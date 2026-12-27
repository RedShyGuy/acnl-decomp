#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShopKodanuki.h"

// vtable +0x278B8 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopMamekichi : public ::AcNpcSpShopKodanuki
{
public:
    AcNpcSpShopMamekichi(); // ModuleShop.cro +0x01ECC4 (import thunk 0x00150C68)
    virtual ~AcNpcSpShopMamekichi(); // ModuleShop.cro +0x01ECEC slot 0x00
    u8 m_Unknown3280[0x7CC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopMamekichi, 0x3A4C);
