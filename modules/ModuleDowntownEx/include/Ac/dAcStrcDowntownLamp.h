#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x34B4 in ModuleDowntownEx.cro, offset_to_top 0, 20 entries
class AcStrcDowntownLamp : public ::UtlBase<AcStrc>
{
public:
    AcStrcDowntownLamp(); // ModuleDowntownEx.cro +0x001AC0 (import thunk 0x00150B70)
};
