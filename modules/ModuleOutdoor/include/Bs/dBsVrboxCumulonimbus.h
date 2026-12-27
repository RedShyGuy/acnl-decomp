#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x97788 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsVrboxCumulonimbus : public ::UtlBase<Base>
{
public:
    BsVrboxCumulonimbus(); // ModuleOutdoor.cro +0x05D934 (import thunk 0x00150C20)
    virtual ~BsVrboxCumulonimbus(); // ModuleOutdoor.cro +0x05D9C4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x05D640 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x05D5F4 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x05D534 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x05D4D4 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05D3DC slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x05D5E0 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x05D5CC slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x05D5A8 slot 0x54
    u8 m_Unknown14[0x124]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVrboxCumulonimbus, 0x138);
