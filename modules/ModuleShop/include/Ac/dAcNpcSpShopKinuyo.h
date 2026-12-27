#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpShop.h"

// vtable +0x26E60 in ModuleShop.cro, offset_to_top 0, 100 entries
class AcNpcSpShopKinuyo : public ::AcNpcSpShop
{
public:
    class LoadHandleHook;
    class SaveHandleHook;
    class TalkRecept;
    AcNpcSpShopKinuyo(); // ModuleShop.cro +0x00DD68 (import thunk 0x00150A98)
    virtual ~AcNpcSpShopKinuyo(); // ModuleShop.cro +0x00DFD0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleShop.cro +0x00D6F8 slot 0x24
    virtual ShopNpcTalkRecept* GetShopRecept(); // ModuleShop.cro +0x00D6EC slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const; // ModuleShop.cro +0x022C8C slot 0x184
    u8 m_Unknown3280[0x860]; // 0x3280 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpShopKinuyo, 0x3AE0);
