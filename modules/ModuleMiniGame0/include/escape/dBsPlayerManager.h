#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF6B8 in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsPlayerManager : public ::UtlBase<Base>
{
public:
    BsPlayerManager(); // ModuleMiniGame0.cro +0x033188 (import thunk 0x00150EB0)
    virtual ~BsPlayerManager(); // ModuleMiniGame0.cro +0x033310 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x032B14 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0325B4 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0302A0 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0301B8 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x02FFFC slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0305EC slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x030594 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x030508 slot 0x54
    u8 m_Unknown14[0x127C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsPlayerManager, 0x1290);
} // namespace escape
