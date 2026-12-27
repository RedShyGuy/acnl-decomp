#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x26B30 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopGrace : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopGrace(); // ModuleShop.cro +0x00A194 (import thunk 0x001509B0)
    virtual ~AcNpcSpShopGrace(); // ModuleShop.cro +0x00A388 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x009DB4 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022C24 slot 0x184
    u8 m_Unknown3280[0x7C0]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopGrace, 0x3A40);
