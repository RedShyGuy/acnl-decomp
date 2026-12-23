#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x67B8 in ModuleReMoCnt.cro, offset_to_top 0, 89 entries
class AcNpcSpRacketsanIn : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpRacketsanIn(); // ModuleReMoCnt.cro +0x00485C (import thunk 0x00150B28)
    virtual ~AcNpcSpRacketsanIn(); // ModuleReMoCnt.cro +0x0049E8 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleReMoCnt.cro +0x005A3C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleReMoCnt.cro +0x005AD8 slot 0x18
    virtual bool Unk0(); // ModuleReMoCnt.cro +0x005624 slot 0x3C
};
