#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0xD6A0 in ModuleCafe.cro, offset_to_top 0, 89 entries
class AcNpcSpMaster : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpMaster(); // ModuleCafe.cro +0x005394 (import thunk 0x001506D0)
    virtual ~AcNpcSpMaster(); // ModuleCafe.cro +0x0055E8 slot 0x00
    u8 m_Unknown1DD4[0x7C4]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpMaster, 0x2598);
