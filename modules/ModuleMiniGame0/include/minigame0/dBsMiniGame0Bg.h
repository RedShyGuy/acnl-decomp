#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace minigame0 {
// vtable +0xE55C8 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsMiniGame0Bg : public ::UtlBase<Base>
{
public:
    BsMiniGame0Bg(); // ModuleMiniGame0.cro +0x0B0DAC (import thunk 0x00150F88)
    virtual ~BsMiniGame0Bg(); // ModuleMiniGame0.cro +0x0B0DDC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x0B0D7C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0B0D58 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0B0D1C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0B0D14 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0B0D0C slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0B0D50 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0B0D48 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x0B0D30 slot 0x54
};
} // namespace minigame0
