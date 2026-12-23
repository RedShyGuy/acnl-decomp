#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x66E58 in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcSpFortuneteller : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpFortuneteller(); // ModuleIndoor.cro +0x03B464 (import thunk 0x00150C40)
    virtual ~AcNpcSpFortuneteller(); // ModuleIndoor.cro +0x03B6C4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x03B1F0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x03B124 slot 0x30
};
