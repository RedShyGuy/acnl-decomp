#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x3248 in ModuleKappei.cro, offset_to_top 0, 89 entries
class AcNpcSpKappei : public ::AcNpcSp
{
public:
    class AsyncAction;
    class TalkRecept;
    AcNpcSpKappei(); // ModuleKappei.cro +0x001E70 (import thunk 0x001506C8)
    virtual ~AcNpcSpKappei(); // ModuleKappei.cro +0x0020A4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleKappei.cro +0x0028CC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleKappei.cro +0x002968 slot 0x18
    u32 GetTypeMask(); // ModuleKappei.cro +0x0024C4 slot 0x3C
    u8 m_Unknown1DD4[0x914]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpKappei, 0x26E8);
