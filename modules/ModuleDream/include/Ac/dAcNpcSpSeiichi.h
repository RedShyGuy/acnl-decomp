#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x134E8 in ModuleDream.cro, offset_to_top 0, 89 entries
class AcNpcSpSeiichi : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSeiichi(); // ModuleDream.cro +0x006F70 (import thunk 0x001507A8)
    virtual ~AcNpcSpSeiichi(); // ModuleDream.cro +0x0070EC slot 0x00
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSeiichi, 0x2524);
