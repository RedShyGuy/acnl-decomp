#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x12B74 in ModuleDowntown.cro, offset_to_top 0, 20 entries
class AcStrcDowntownAtt : public ::UtlBase<AcStrc>
{
public:
    AcStrcDowntownAtt(); // ModuleDowntown.cro +0x003144 (import thunk 0x00150AB8)
};
