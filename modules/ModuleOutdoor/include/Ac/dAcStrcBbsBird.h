#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"
#include "bgcheck/dMoveBg.h"

// vtable +0x94230 in ModuleOutdoor.cro, offset_to_top 0, 61 entries
// vtable +0x9432C in ModuleOutdoor.cro, offset_to_top -140, 4 entries
class AcStrcBbsBird : public ::UtlBase<AcStrc>, public ::bgcheck::MoveBg
{
public:
    AcStrcBbsBird(); // ModuleOutdoor.cro +0x01D648 (import thunk 0x00150708)
    virtual ~AcStrcBbsBird(); // ModuleOutdoor.cro +0x01D7C8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x01D40C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x01D3E8 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x01C0BC slot 0xD8
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x01BFD0 slot 0xDC
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x01B4F4 slot 0xE0
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x01C53C slot 0xE4
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x01C458 slot 0xE8
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x01C2EC slot 0xEC
    u8 m_UnknownD4[0x384]; // 0xD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcBbsBird, 0x458);
