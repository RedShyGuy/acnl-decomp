#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "sead/hostio/seadNode.h"

// vtable +0xF5B8 in ModuleTrain.cro, offset_to_top 0, 89 entries
// vtable +0xF724 in ModuleTrain.cro, offset_to_top -7636, 1 entries
class AcNpcSpExchangeMaster : public ::AcNpcSp, public ::sead::hostio::Node
{
public:
    class TalkRecept;
    AcNpcSpExchangeMaster(); // ModuleTrain.cro +0x00A9B0 (import thunk 0x00150CB0)
    virtual ~AcNpcSpExchangeMaster(); // ModuleTrain.cro +0x00AA98 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleTrain.cro +0x00D16C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTrain.cro +0x00D208 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTrain.cro +0x00A7D8 slot 0x24
    u32 GetTypeMask(); // ModuleTrain.cro +0x00C074 slot 0x3C
    u8 m_Unknown1DD8[0x7A8]; // 0x1DD8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpExchangeMaster, 0x2580);
