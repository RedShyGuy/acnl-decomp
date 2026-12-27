#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x13D0C in ModuleClub.cro, offset_to_top 0, 91 entries
class AcNpcSpSisyo : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSisyo(); // ModuleClub.cro +0x003388 (import thunk 0x00150600)
    virtual ~AcNpcSpSisyo(); // ModuleClub.cro +0x0035C4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x0031B8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleClub.cro +0x0031B4 slot 0x30
    u8 m_Unknown1DD4[0x8A8]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSisyo, 0x267C);
