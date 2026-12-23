#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0x2733C in ModuleFtr.cro, offset_to_top 0, 16 entries
class BsObjControl : public ::Base
{
public:
    BsObjControl(); // ModuleFtr.cro +0x0097B4 (import thunk 0x00150650)
    virtual ~BsObjControl(); // ModuleFtr.cro +0x00991C slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleFtr.cro +0x008E24 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleFtr.cro +0x009624 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleFtr.cro +0x009614 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleFtr.cro +0x008E1C slot 0x30
    virtual bool Unk0(); // ModuleFtr.cro +0x01EB6C slot 0x3C
};
