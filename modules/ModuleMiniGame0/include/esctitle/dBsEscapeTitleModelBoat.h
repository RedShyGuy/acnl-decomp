#pragma once

#include "decomp.h"
#include "esctitle/dBsEscapeTitleModel.h"

namespace esctitle {
// vtable +0xE5380 in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsEscapeTitleModelBoat : public ::esctitle::BsEscapeTitleModel
{
public:
    BsEscapeTitleModelBoat(); // ctor address unknown
    virtual ~BsEscapeTitleModelBoat(); // ModuleMiniGame0.cro +0x0ABD88 slot 0x00
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0ABC78 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0113E4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0ABB54 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0ABAC4 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0114F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0114F0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x0ABBA4 slot 0x54
};
} // namespace esctitle
