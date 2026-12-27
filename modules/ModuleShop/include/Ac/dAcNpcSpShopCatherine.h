#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x27588 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopCatherine : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopCatherine(); // ModuleShop.cro +0x01D3DC (import thunk 0x00150C58)
    virtual ~AcNpcSpShopCatherine(); // ModuleShop.cro +0x01D618 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x01D138 slot 0x24
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x01D12C slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022E7C slot 0x184
    u8 m_Unknown3280[0x7DC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopCatherine, 0x3A5C);
