#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0xD864 in ModuleCafe.cro, offset_to_top 0, 89 entries
class AcNpcSpCafeTalk : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpCafeTalk(); // ModuleCafe.cro +0x00606C (import thunk 0x001508A0)
    virtual ~AcNpcSpCafeTalk(); // ModuleCafe.cro +0x006200 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleCafe.cro +0x00CAAC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleCafe.cro +0x00CB48 slot 0x18
    u32 GetTypeMask(); // ModuleCafe.cro +0x00AF80 slot 0x3C
    u8 m_Unknown1DD4[0x75C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpCafeTalk, 0x2530);
