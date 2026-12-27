#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x94344 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsVrboxAurora : public ::UtlBase<Base>
{
public:
    BsVrboxAurora(); // ModuleOutdoor.cro +0x01DCB8 (import thunk 0x00150730)
    virtual ~BsVrboxAurora(); // ModuleOutdoor.cro +0x0001B5 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x01DB04 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x01DAB8 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x01D9F0 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x01D994 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x01D844 slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x01DA98 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x01DA84 slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x01DA60 slot 0x54
    u8 m_Unknown14[0x144]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVrboxAurora, 0x158);
