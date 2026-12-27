#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0xF44C in ModuleTrain.cro, offset_to_top 0, 89 entries
class AcNpcSpExchangeReset : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpExchangeReset(); // ModuleTrain.cro +0x009CCC (import thunk 0x00150C30)
    virtual ~AcNpcSpExchangeReset(); // ModuleTrain.cro +0x009D78 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleTrain.cro +0x009B8C slot 0x24
    u8 m_Unknown1DD4[0x77C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpExchangeReset, 0x2550);
