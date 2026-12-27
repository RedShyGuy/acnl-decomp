#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x66C0 in ModulePlSelect.cro, offset_to_top 0, 23 entries
class AcRobjPlayerSelect : public ::UtlBase<Actor>
{
public:
    AcRobjPlayerSelect(); // ModulePlSelect.cro +0x004738 (import thunk 0x00150B58)
    virtual ~AcRobjPlayerSelect(); // ModulePlSelect.cro +0x004840 slot 0x00
    virtual oml::framework::Result Initialize(); // ModulePlSelect.cro +0x004E14 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModulePlSelect.cro +0x004EB0 slot 0x18
    virtual oml::framework::Result Calc(); // ModulePlSelect.cro +0x004648 slot 0x24
    virtual oml::framework::Result Draw(); // ModulePlSelect.cro +0x004630 slot 0x30
    virtual bool StartInitialize(); // ModulePlSelect.cro +0x0043A0 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModulePlSelect.cro +0x0042B8 slot 0x48
    virtual bool EndInitialize(); // ModulePlSelect.cro +0x003EEC slot 0x4C
    virtual bool StartFinalize(); // ModulePlSelect.cro +0x0045E0 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModulePlSelect.cro +0x0045D8 slot 0x54
    virtual bool EndFinalize(); // ModulePlSelect.cro +0x0044F8 slot 0x58
    u8 m_Unknown48[0x3E4]; // 0x48 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjPlayerSelect, 0x42C);
