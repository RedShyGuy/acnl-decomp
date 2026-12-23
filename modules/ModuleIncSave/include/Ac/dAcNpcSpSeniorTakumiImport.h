#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x1E3F8 in ModuleIncSave.cro, offset_to_top 0, 89 entries
class AcNpcSpSeniorTakumiImport : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpSeniorTakumiImport(); // ModuleIncSave.cro +0x008C84 (import thunk 0x00150D68)
    virtual ~AcNpcSpSeniorTakumiImport(); // ModuleIncSave.cro +0x008D5C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIncSave.cro +0x008AA0 slot 0x24
};
