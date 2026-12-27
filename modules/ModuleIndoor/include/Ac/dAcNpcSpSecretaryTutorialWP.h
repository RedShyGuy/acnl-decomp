#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x6775C in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcSpSecretaryTutorialWP : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSecretaryTutorialWP(); // ModuleIndoor.cro +0x041E94 (import thunk 0x00150D80)
    virtual ~AcNpcSpSecretaryTutorialWP(); // ModuleIndoor.cro +0x04201C slot 0x00
    u8 m_Unknown1DD4[0x770]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpSecretaryTutorialWP, 0x2544);
