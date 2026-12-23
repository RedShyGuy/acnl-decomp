#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x26918 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopKate : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopKate(); // ModuleShop.cro +0x0070E8 (import thunk 0x001508F8)
    virtual ~AcNpcSpShopKate(); // ModuleShop.cro +0x0072E4 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x006CD0 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022C08 slot 0x184
};
