#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0xDBD4 in ModuleAutoCamp.cro, offset_to_top 0, 100 entries
class AcNpcSpShopCamp : public ::AcNpcSpShop
{
public:
    class AddSaveHook;
    class DownloadHook;
    class TalkRecept;
    AcNpcSpShopCamp(); // ModuleAutoCamp.cro +0x007D84 (import thunk 0x001508E8)
    virtual ~AcNpcSpShopCamp(); // ModuleAutoCamp.cro +0x008074 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleAutoCamp.cro +0x007988 slot 0x24
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleAutoCamp.cro +0x0077CC slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleAutoCamp.cro +0x00B190 slot 0x184
    u8 m_Unknown3280[0x9DC]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopCamp, 0x3C5C);
