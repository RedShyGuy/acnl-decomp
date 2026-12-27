#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0xF008 in ModuleTrain.cro, offset_to_top 0, 89 entries
class AcNpcSpTrain : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpTrain(); // ModuleTrain.cro +0x0035E0 (import thunk 0x00150608)
    virtual ~AcNpcSpTrain(); // ModuleTrain.cro +0x0038F0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleTrain.cro +0x002FD8 slot 0x24
    u8 m_Unknown1DD4[0x144C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpTrain, 0x3220);
