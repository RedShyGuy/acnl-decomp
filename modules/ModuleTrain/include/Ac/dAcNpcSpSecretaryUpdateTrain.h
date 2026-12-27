#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0xF73C in ModuleTrain.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryUpdateTrain : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryUpdateTrain(); // ModuleTrain.cro +0x00BD14 (import thunk 0x00150D98)
    virtual ~AcNpcSpSecretaryUpdateTrain(); // ModuleTrain.cro +0x00BE2C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleTrain.cro +0x00B0B8 slot 0x24
    u8 m_Unknown1DD4[0x788]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryUpdateTrain, 0x255C);
