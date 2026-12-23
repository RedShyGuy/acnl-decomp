#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x6752C in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcSpTakumiChipTutorial : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpTakumiChipTutorial(); // ModuleIndoor.cro +0x040FE0 (import thunk 0x00150D70)
    virtual ~AcNpcSpTakumiChipTutorial(); // ModuleIndoor.cro +0x041190 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x040F6C slot 0x24
};
