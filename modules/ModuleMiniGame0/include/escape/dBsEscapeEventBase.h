#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDFB14 in ModuleMiniGame0.cro, offset_to_top 0, 39 entries
class BsEscapeEventBase : public ::UtlBase<Base>
{
public:
    BsEscapeEventBase(); // ctor address unknown
    virtual ~BsEscapeEventBase(); // ModuleMiniGame0.cro +0x0431CC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x04319C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x043064 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x03FA8C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x03FA84 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x03FA4C slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x03FAA8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x03FAA0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x03FA94 slot 0x54
};
} // namespace escape
