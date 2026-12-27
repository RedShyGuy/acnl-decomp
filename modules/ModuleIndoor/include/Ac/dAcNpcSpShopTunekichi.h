#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x66FC4 in ModuleIndoor.cro, offset_to_top 0, 100 entries
class AcNpcSpShopTunekichi : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopTunekichi(); // ModuleIndoor.cro +0x03C430 (import thunk 0x00150C80)
    virtual ~AcNpcSpShopTunekichi(); // ModuleIndoor.cro +0x03C628 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleIndoor.cro +0x03BFF0 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleIndoor.cro +0x05A804 slot 0x184
    u8 m_Unknown3280[0x7C4]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopTunekichi, 0x3A44);
