#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x10834 in ModuleTour.cro, offset_to_top 0, 100 entries
class AcNpcSpShopIsland : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopIsland(); // ModuleTour.cro +0x00806C (import thunk 0x00150A90)
    virtual ~AcNpcSpShopIsland(); // ModuleTour.cro +0x008280 slot 0x00
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleTour.cro +0x007FF0 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleTour.cro +0x00D140 slot 0x184
    u8 m_Unknown3280[0x7CC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopIsland, 0x3A4C);
