#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x12D64 in ModuleDowntown.cro, offset_to_top 0, 20 entries
class AcStrcDowntownBench : public ::UtlBase<AcStrc>
{
public:
    AcStrcDowntownBench(); // ModuleDowntown.cro +0x00D5B4 (import thunk 0x00150C00)
};
