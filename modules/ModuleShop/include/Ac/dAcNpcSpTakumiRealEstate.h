#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x27F98 in ModuleShop.cro, offset_to_top 0, 89 entries
class AcNpcSpTakumiRealEstate : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpTakumiRealEstate(); // ModuleShop.cro +0x0223D8 (import thunk 0x00150D28)
    virtual ~AcNpcSpTakumiRealEstate(); // ModuleShop.cro +0x022558 slot 0x00
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpTakumiRealEstate, 0x2524);
