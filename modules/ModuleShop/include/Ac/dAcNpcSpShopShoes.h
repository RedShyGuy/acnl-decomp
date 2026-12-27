#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x26CC8 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopShoes : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopShoes(); // ModuleShop.cro +0x00B180 (import thunk 0x001509B8)
    virtual ~AcNpcSpShopShoes(); // ModuleShop.cro +0x00B370 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x00AD18 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022C58 slot 0x184
    u8 m_Unknown3280[0x7C8]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopShoes, 0x3A48);
