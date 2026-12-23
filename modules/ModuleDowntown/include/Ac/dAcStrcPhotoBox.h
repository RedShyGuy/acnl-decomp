#pragma once

#include "decomp.h"
#include "Ac/dAcStrc.h"
#include "Utl/dUtlBase.h"

// vtable +0x127AC in ModuleDowntown.cro, offset_to_top 0, 20 entries
class AcStrcPhotoBox : public ::UtlBase<AcStrc>
{
public:
    AcStrcPhotoBox(); // ModuleDowntown.cro +0x002118 (import thunk 0x001507F0)
};
