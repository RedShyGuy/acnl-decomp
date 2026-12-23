#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x21CC in ModulePoliceBox.cro, offset_to_top 0, 100 entries
class AcNpcSpShopPolice : public ::AcNpcSpShop
{
public:
    class TalkRecept;
    AcNpcSpShopPolice(); // ctor address unknown
    virtual ~AcNpcSpShopPolice(); // ModulePoliceBox.cro +0x00155C slot 0x00
    virtual oml::framework::Result Initialize(); // ModulePoliceBox.cro +0x001E18 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModulePoliceBox.cro +0x001EB4 slot 0x18
    virtual bool Unk0(); // ModulePoliceBox.cro +0x001C9C slot 0x3C
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModulePoliceBox.cro +0x000C28 slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModulePoliceBox.cro +0x001C74 slot 0x184
};
