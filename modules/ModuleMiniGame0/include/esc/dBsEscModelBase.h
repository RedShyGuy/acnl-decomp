#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace esc {
// vtable +0xDEA84 in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsEscModelBase : public ::UtlBase<Base>
{
public:
    BsEscModelBase(); // ctor address unknown
    virtual ~BsEscModelBase(); // ModuleMiniGame0.cro +0x070460 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x01179C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0116F4 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0113E4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0113DC slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0113D4 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0114F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0114F0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x06F940 slot 0x54
};
} // namespace esc
