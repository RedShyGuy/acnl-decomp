#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x26FF8 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopRemake : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopRemake(); // ModuleShop.cro +0x010E64 (import thunk 0x00150AA0)
    virtual ~AcNpcSpShopRemake(); // ModuleShop.cro +0x01108C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x010CE0 slot 0x24
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x010CD4 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022CA8 slot 0x184
    u8 m_Unknown3280[0x814]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopRemake, 0x3A94);
