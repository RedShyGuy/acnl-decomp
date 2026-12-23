#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x93AA8 in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsBuoyString : public ::UtlBase<Base>
{
public:
    BsBuoyString(); // ctor address unknown
    virtual ~BsBuoyString(); // ModuleOutdoor.cro +0x017910 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x017818 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x0177B8 slot 0x30
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x017680 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x0175E0 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x017400 slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x017734 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x01772C slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x0176E0 slot 0x54
};
