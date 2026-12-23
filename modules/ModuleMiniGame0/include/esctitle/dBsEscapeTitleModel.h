#pragma once

#include "decomp.h"
#include "esc/dBsEscModelBase.h"

namespace esctitle {
// vtable +0xE52EC in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsEscapeTitleModel : public ::esc::BsEscModelBase
{
public:
    BsEscapeTitleModel(); // ctor address unknown
    virtual ~BsEscapeTitleModel(); // ModuleMiniGame0.cro +0x0ABAA4 slot 0x00
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0113E4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0113DC slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0113D4 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0114F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0114F0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x06F940 slot 0x54
};
} // namespace esctitle
