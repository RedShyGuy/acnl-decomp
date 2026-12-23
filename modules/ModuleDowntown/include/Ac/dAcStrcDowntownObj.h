#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x12C6C in ModuleDowntown.cro, offset_to_top 0, 20 entries
class AcStrcDowntownObj : public ::UtlBase<AcStrc>
{
public:
    AcStrcDowntownObj(); // ModuleDowntown.cro +0x00CBD8 (import thunk 0x00150AC0)
};
