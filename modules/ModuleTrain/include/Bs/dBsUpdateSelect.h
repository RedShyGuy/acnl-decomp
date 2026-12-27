#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "script/dITalkRecept.h"
#include "state/dMode.h"

// vtable +0xF1A8 in ModuleTrain.cro, offset_to_top 0, 16 entries
// vtable +0xF1F0 in ModuleTrain.cro, offset_to_top -20, 63 entries
// vtable +0xF2F4 in ModuleTrain.cro, offset_to_top -144, 3 entries
class BsUpdateSelect : public ::Base, public ::script::ITalkRecept, public ::state::Mode<BsUpdateSelect>
{
public:
    BsUpdateSelect(); // ModuleTrain.cro +0x006018 (import thunk 0x00150820)
    virtual ~BsUpdateSelect(); // ModuleTrain.cro +0x0061C8 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleTrain.cro +0x005AFC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTrain.cro +0x005EE4 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTrain.cro +0x005E40 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleTrain.cro +0x005AE0 slot 0x30
    u8 m_UnknownB4[0x44]; // 0xB4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsUpdateSelect, 0xF8);
