#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0x15618 in ModuleAmiiboCamera.cro, offset_to_top 0, 16 entries
class BsMenuAmiiboShutter : public ::Base
{
public:
    BsMenuAmiiboShutter(); // ModuleAmiiboCamera.cro +0x00DC34 (import thunk 0x00150C08)
    virtual ~BsMenuAmiiboShutter(); // ModuleAmiiboCamera.cro +0x00DCA4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleAmiiboCamera.cro +0x00DA1C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleAmiiboCamera.cro +0x00DBE0 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleAmiiboCamera.cro +0x00DB98 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleAmiiboCamera.cro +0x00D9F0 slot 0x30
    u8 m_Unknown14[0x40]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsMenuAmiiboShutter, 0x54);
