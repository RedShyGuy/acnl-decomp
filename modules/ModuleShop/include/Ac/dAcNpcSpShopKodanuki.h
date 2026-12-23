#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x2738C in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopKodanuki : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopKodanuki(); // ctor address unknown
    virtual ~AcNpcSpShopKodanuki(); // ModuleShop.cro +0x01AAC0 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x01A42C slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022DF8 slot 0x184
};
