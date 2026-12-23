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
};
