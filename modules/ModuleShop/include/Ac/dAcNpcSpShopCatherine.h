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
};
