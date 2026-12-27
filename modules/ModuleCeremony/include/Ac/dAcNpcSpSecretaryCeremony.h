#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x5594 in ModuleCeremony.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryCeremony : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryCeremony(); // ModuleCeremony.cro +0x001480 (import thunk 0x00150D48)
    virtual ~AcNpcSpSecretaryCeremony(); // ModuleCeremony.cro +0x0015FC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleCeremony.cro +0x001434 slot 0x24
    u8 m_Unknown1DD4[0x750]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryCeremony, 0x2524);
