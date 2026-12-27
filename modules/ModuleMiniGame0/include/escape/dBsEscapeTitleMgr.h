#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF958 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeTitleMgr : public ::UtlBase<Base>
{
public:
    BsEscapeTitleMgr(); // ModuleMiniGame0.cro +0x03A368 (import thunk 0x00150ED0)
    virtual ~BsEscapeTitleMgr(); // ModuleMiniGame0.cro +0x03A708 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x03A168 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x03A088 slot 0x30
    virtual void OnNotify(); // ModuleMiniGame0.cro +0x03594C slot 0x38
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x035800 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0350AC slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x034D30 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x035B30 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0359C8 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x035990 slot 0x54
    u8 m_Unknown14[0x25150]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeTitleMgr, 0x25164);
} // namespace escape
