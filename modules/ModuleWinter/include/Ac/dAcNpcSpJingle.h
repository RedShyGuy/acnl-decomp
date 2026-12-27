#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x12618 in ModuleWinter.cro, offset_to_top 0, 89 entries
class AcNpcSpJingle : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpJingle(); // ModuleWinter.cro +0x00C258 (import thunk 0x001506C0)
    virtual ~AcNpcSpJingle(); // ModuleWinter.cro +0x00C410 slot 0x00
    u8 m_Unknown1DD4[0x75C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpJingle, 0x2530);
