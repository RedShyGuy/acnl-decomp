#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0xDE70C in ModuleMiniGame0.cro, offset_to_top 0, 25 entries
class BsMiniGame0Mgr : public ::UtlBase<Base>
{
public:
    class NfpTagWork;
    BsMiniGame0Mgr(); // ModuleMiniGame0.cro +0x0057A4 (import thunk 0x00150810)
    virtual ~BsMiniGame0Mgr(); // ModuleMiniGame0.cro +0x005A68 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMiniGame0.cro +0x0D79D8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMiniGame0.cro +0x0D7A74 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x004900 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0048A8 slot 0x30
    u32 GetTypeMask(); // ModuleMiniGame0.cro +0x0B7470 slot 0x3C
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x001C1C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x001980 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x001860 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x002BC4 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x002BBC slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x0029B4 slot 0x54
    u8 m_Unknown14[0x1874]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsMiniGame0Mgr, 0x1888);
