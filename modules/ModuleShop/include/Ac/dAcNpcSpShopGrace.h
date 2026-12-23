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
};
