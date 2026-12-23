#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x8550 in ModuleExhibition.cro, offset_to_top 0, 20 entries
class AcStrcModelHouse : public ::UtlBase<AcStrc>
{
public:
    AcStrcModelHouse(); // ModuleExhibition.cro +0x0019E8 (import thunk 0x001509D0)
};
