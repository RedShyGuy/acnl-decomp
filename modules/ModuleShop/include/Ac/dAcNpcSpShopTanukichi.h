#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x27A50 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopTanukichi : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopTanukichi(); // ModuleShop.cro +0x021850 (import thunk 0x00150C70)
    virtual ~AcNpcSpShopTanukichi(); // ModuleShop.cro +0x021A54 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x0213E8 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022F84 slot 0x184
};
