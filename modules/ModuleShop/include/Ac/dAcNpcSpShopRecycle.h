#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x27190 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopRecycle : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopRecycle(); // ModuleShop.cro +0x01684C (import thunk 0x00150B48)
    virtual ~AcNpcSpShopRecycle(); // ModuleShop.cro +0x016A40 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x016360 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022CE4 slot 0x184
    u8 m_Unknown3280[0x7E0]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopRecycle, 0x3A60);
