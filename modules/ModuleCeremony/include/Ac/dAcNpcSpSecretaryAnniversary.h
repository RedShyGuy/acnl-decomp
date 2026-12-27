#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x5700 in ModuleCeremony.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryAnniversary : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryAnniversary(); // ModuleCeremony.cro +0x003660 (import thunk 0x00150D90)
    virtual ~AcNpcSpSecretaryAnniversary(); // ModuleCeremony.cro +0x00381C slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleCeremony.cro +0x003EA0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleCeremony.cro +0x003F3C slot 0x18
    u32 GetTypeMask(); // ModuleCeremony.cro +0x003BBC slot 0x3C
    u8 m_Unknown1DD4[0x768]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryAnniversary, 0x253C);
