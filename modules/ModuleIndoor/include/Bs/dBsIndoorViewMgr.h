#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x664A4 in ModuleIndoor.cro, offset_to_top 0, 22 entries
class BsIndoorViewMgr : public ::UtlBase<Base>
{
public:
    BsIndoorViewMgr(); // ModuleIndoor.cro +0x01FF3C (import thunk 0x00150940)
    virtual ~BsIndoorViewMgr(); // ModuleIndoor.cro +0x020214 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x01F840 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x01F69C slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x01D7F8 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x01D100 slot 0x44
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x01B158 slot 0x48
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x01E2F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x01DDC0 slot 0x50
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x01DCE4 slot 0x54
    u8 m_Unknown14[0x6F50]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsIndoorViewMgr, 0x6F64);
