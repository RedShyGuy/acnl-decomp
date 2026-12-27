#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x1E28C in ModuleIncSave.cro, offset_to_top 0, 89 entries
class AcNpcSpManualImport : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpManualImport(); // ModuleIncSave.cro +0x008148 (import thunk 0x00150BC8)
    virtual ~AcNpcSpManualImport(); // ModuleIncSave.cro +0x0082C0 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleIncSave.cro +0x018DAC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleIncSave.cro +0x018E48 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleIncSave.cro +0x0074BC slot 0x24
    u32 GetTypeMask(); // ModuleIncSave.cro +0x017D10 slot 0x3C
    u8 m_Unknown1DD4[0x7D4]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpManualImport, 0x25A8);
