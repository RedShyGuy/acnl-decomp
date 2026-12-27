#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x27720 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopGardening : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopGardening(); // ModuleShop.cro +0x01E620 (import thunk 0x00150C60)
    virtual ~AcNpcSpShopGardening(); // ModuleShop.cro +0x01E810 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x01E188 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022F20 slot 0x184
    u8 m_Unknown3280[0x7C0]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopGardening, 0x3A40);
