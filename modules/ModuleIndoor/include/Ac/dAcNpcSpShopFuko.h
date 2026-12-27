#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x660A0 in ModuleIndoor.cro, offset_to_top 0, 100 entries
class AcNpcSpShopFuko : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopFuko(); // ModuleIndoor.cro +0x019B14 (import thunk 0x001508F0)
    virtual ~AcNpcSpShopFuko(); // ModuleIndoor.cro +0x019D64 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleIndoor.cro +0x0199C4 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleIndoor.cro +0x05A484 slot 0x184
    u8 m_Unknown3280[0x7F4]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopFuko, 0x3A74);
